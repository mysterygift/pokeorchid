HolonResearchTower_2F_MapScripts::
# 7 "data/maps/HolonResearchTower_2F/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, HolonResearchTower_2F_MapScripts_MAP_SCRIPT_ON_LOAD
# 10 "data/maps/HolonResearchTower_2F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, HolonResearchTower_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

HolonResearchTower_2F_MapScripts_MAP_SCRIPT_ON_LOAD:
# 8 "data/maps/HolonResearchTower_2F/scripts.pory"
	call HolonResearchTower_2F_EventScript_SetDomes
	return

HolonResearchTower_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 11 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_HOLON_TOWER, 4
	goto_if_ge HolonResearchTower_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

HolonResearchTower_2F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 12 "data/maps/HolonResearchTower_2F/scripts.pory"
	setobjectmovementtype LOCALID_HOLON_FABA, MOVEMENT_TYPE_FACE_DOWN
	return


HolonResearchTower_2F_EventScript_SetDomes::
# 18 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, HolonResearchTower_2F_EventScript_SetDomes_2
# 18 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_HOLON_TOWER, 2
	goto_if_ge HolonResearchTower_2F_EventScript_SetDomes_2
HolonResearchTower_2F_EventScript_SetDomes_1:
# 22 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, HolonResearchTower_2F_EventScript_SetDomes_7
# 22 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_HOLON_TOWER, 3
	goto_if_ge HolonResearchTower_2F_EventScript_SetDomes_7
HolonResearchTower_2F_EventScript_SetDomes_6:
# 26 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, HolonResearchTower_2F_EventScript_SetDomes_11
# 26 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_HOLON_TOWER, 4
	goto_if_ge HolonResearchTower_2F_EventScript_SetDomes_11
	return

HolonResearchTower_2F_EventScript_SetDomes_2:
# 19 "data/maps/HolonResearchTower_2F/scripts.pory"
	setmetatile 3, 9, METATILE_HolonLab_MachineB_DomeL_Off, TRUE
# 20 "data/maps/HolonResearchTower_2F/scripts.pory"
	setmetatile 4, 9, METATILE_HolonLab_MachineB_DomeR_Off, TRUE
	goto HolonResearchTower_2F_EventScript_SetDomes_1

HolonResearchTower_2F_EventScript_SetDomes_7:
# 23 "data/maps/HolonResearchTower_2F/scripts.pory"
	setmetatile 15, 9, METATILE_HolonLab_MachineA_DomeL_Off, TRUE
# 24 "data/maps/HolonResearchTower_2F/scripts.pory"
	setmetatile 16, 9, METATILE_HolonLab_MachineA_DomeR_Off, TRUE
	goto HolonResearchTower_2F_EventScript_SetDomes_6

HolonResearchTower_2F_EventScript_SetDomes_11:
# 27 "data/maps/HolonResearchTower_2F/scripts.pory"
	setmetatile 9, 5, METATILE_HolonLab_MachineC_DomeL_Off, TRUE
# 28 "data/maps/HolonResearchTower_2F/scripts.pory"
	setmetatile 10, 5, METATILE_HolonLab_MachineC_DomeR_Off, TRUE
	return


HolonResearchTower_2F_EventScript_SwitchedOff::
# 34 "data/maps/HolonResearchTower_2F/scripts.pory"
	playse SE_PC_OFF
# 35 "data/maps/HolonResearchTower_2F/scripts.pory"
	call HolonResearchTower_2F_EventScript_SetDomes
# 36 "data/maps/HolonResearchTower_2F/scripts.pory"
	callnative Holon_TowerRefresh
# 37 "data/maps/HolonResearchTower_2F/scripts.pory"
	special DrawWholeMapView
# 38 "data/maps/HolonResearchTower_2F/scripts.pory"
	waitse
# 39 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_EventScript_SwitchedOff_Text_0, MSGBOX_DEFAULT
	return


HolonResearchTower_2F_EventScript_MachineB::
# 55 "data/maps/HolonResearchTower_2F/scripts.pory"
	lockall
# 56 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, HolonResearchTower_2F_EventScript_MachineB_2
# 56 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_HOLON_TOWER, 2
	goto_if_ge HolonResearchTower_2F_EventScript_MachineB_2
# 61 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_MachineAsk, MSGBOX_YESNO
# 62 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq HolonResearchTower_2F_EventScript_MachineB_7
HolonResearchTower_2F_EventScript_MachineB_6:
# 66 "data/maps/HolonResearchTower_2F/scripts.pory"
	releaseall
	return

HolonResearchTower_2F_EventScript_MachineB_2:
# 57 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_MachineOff, MSGBOX_DEFAULT
# 58 "data/maps/HolonResearchTower_2F/scripts.pory"
	releaseall
	end

HolonResearchTower_2F_EventScript_MachineB_7:
# 63 "data/maps/HolonResearchTower_2F/scripts.pory"
	setvar VAR_HOLON_TOWER, 2
# 64 "data/maps/HolonResearchTower_2F/scripts.pory"
	call HolonResearchTower_2F_EventScript_SwitchedOff
	goto HolonResearchTower_2F_EventScript_MachineB_6


HolonResearchTower_2F_EventScript_MachineA::
# 70 "data/maps/HolonResearchTower_2F/scripts.pory"
	lockall
# 71 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, HolonResearchTower_2F_EventScript_MachineA_2
# 71 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_HOLON_TOWER, 3
	goto_if_ge HolonResearchTower_2F_EventScript_MachineA_2
# 76 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_HOLON_TOWER, 2
	goto_if_lt HolonResearchTower_2F_EventScript_MachineA_7
# 81 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_MachineAsk, MSGBOX_YESNO
# 82 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq HolonResearchTower_2F_EventScript_MachineA_10
HolonResearchTower_2F_EventScript_MachineA_9:
# 86 "data/maps/HolonResearchTower_2F/scripts.pory"
	releaseall
	return

HolonResearchTower_2F_EventScript_MachineA_2:
# 72 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_MachineOff, MSGBOX_DEFAULT
# 73 "data/maps/HolonResearchTower_2F/scripts.pory"
	releaseall
	end

HolonResearchTower_2F_EventScript_MachineA_7:
# 77 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_MachineStuck, MSGBOX_DEFAULT
# 78 "data/maps/HolonResearchTower_2F/scripts.pory"
	releaseall
	end

HolonResearchTower_2F_EventScript_MachineA_10:
# 83 "data/maps/HolonResearchTower_2F/scripts.pory"
	setvar VAR_HOLON_TOWER, 3
# 84 "data/maps/HolonResearchTower_2F/scripts.pory"
	call HolonResearchTower_2F_EventScript_SwitchedOff
	goto HolonResearchTower_2F_EventScript_MachineA_9


HolonResearchTower_2F_EventScript_MachineC::
# 90 "data/maps/HolonResearchTower_2F/scripts.pory"
	lockall
# 91 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, HolonResearchTower_2F_EventScript_MachineC_2
# 91 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_HOLON_TOWER, 4
	goto_if_ge HolonResearchTower_2F_EventScript_MachineC_2
# 96 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_HOLON_TOWER, 3
	goto_if_lt HolonResearchTower_2F_EventScript_MachineC_7
# 101 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_MachineAsk, MSGBOX_YESNO
# 102 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq HolonResearchTower_2F_EventScript_MachineC_10
# 106 "data/maps/HolonResearchTower_2F/scripts.pory"
	setvar VAR_HOLON_TOWER, 4
# 107 "data/maps/HolonResearchTower_2F/scripts.pory"
	call HolonResearchTower_2F_EventScript_SwitchedOff
# 108 "data/maps/HolonResearchTower_2F/scripts.pory"
	closemessage
# 110 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement LOCALID_HOLON_FABA, HolonResearchTower_2F_EventScript_MachineC_Movement_0
# 111 "data/maps/HolonResearchTower_2F/scripts.pory"
	waitmovement 0
# 112 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_EventScript_MachineC_Text_0, MSGBOX_DEFAULT
# 113 "data/maps/HolonResearchTower_2F/scripts.pory"
	closemessage
# 114 "data/maps/HolonResearchTower_2F/scripts.pory"
	call HolonResearchTower_2F_EventScript_FabaWalksOver
# 115 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto HolonResearchTower_2F_EventScript_FabaBattleFromSwitch
	return

HolonResearchTower_2F_EventScript_MachineC_2:
# 92 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_MachineOff, MSGBOX_DEFAULT
# 93 "data/maps/HolonResearchTower_2F/scripts.pory"
	releaseall
	end

HolonResearchTower_2F_EventScript_MachineC_7:
# 97 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_MachineStuck, MSGBOX_DEFAULT
# 98 "data/maps/HolonResearchTower_2F/scripts.pory"
	releaseall
	end

HolonResearchTower_2F_EventScript_MachineC_10:
# 103 "data/maps/HolonResearchTower_2F/scripts.pory"
	releaseall
	end


# 120 "data/maps/HolonResearchTower_2F/scripts.pory"

# 121 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_FabaBattleFromSwitch::
# 122 "data/maps/HolonResearchTower_2F/scripts.pory"
	trainerbattle LOCALID_HOLON_FABA, TRAINER_HOLON_FABA, HolonResearchTower_2F_Text_FabaIntro, HolonResearchTower_2F_Text_FabaDefeat, HolonResearchTower_2F_EventScript_FabaDefeated, LOCALID_NONE, TRAINER_NONE, NULL, NULL, NULL, NULL, NULL, FALSE, TRUE, FALSE, FALSE, FALSE, TRUE, FALSE, FALSE
# 123 "data/maps/HolonResearchTower_2F/scripts.pory"
	releaseall
# 124 "data/maps/HolonResearchTower_2F/scripts.pory"
	end

HolonResearchTower_2F_EventScript_FabaWalksOver::
# 129 "data/maps/HolonResearchTower_2F/scripts.pory"
	getplayerxy VAR_0x8004, VAR_0x8005
# 130 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_0x8004, 8
	goto_if_eq HolonResearchTower_2F_EventScript_FabaWalksOver_12
HolonResearchTower_2F_EventScript_FabaWalksOver_11:
# 133 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_0x8004, 8
	goto_if_eq HolonResearchTower_2F_EventScript_FabaWalksOver_3
# 136 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_0x8005, 4
	goto_if_eq HolonResearchTower_2F_EventScript_FabaWalksOver_4
# 143 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_0x8005, 7
	goto_if_eq HolonResearchTower_2F_EventScript_FabaWalksOver_5
# 150 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_0x8005, 5
	goto_if_eq HolonResearchTower_2F_EventScript_FabaWalksOver_6
# 154 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement LOCALID_HOLON_FABA, HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_9
# 155 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_10
HolonResearchTower_2F_EventScript_FabaWalksOver_1:
# 157 "data/maps/HolonResearchTower_2F/scripts.pory"
	waitmovement 0
	return

HolonResearchTower_2F_EventScript_FabaWalksOver_2:
# 131 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement LOCALID_HOLON_FABA, HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_0
# 132 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_1
	goto HolonResearchTower_2F_EventScript_FabaWalksOver_1

HolonResearchTower_2F_EventScript_FabaWalksOver_3:
# 134 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement LOCALID_HOLON_FABA, HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_2
# 135 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_1
	goto HolonResearchTower_2F_EventScript_FabaWalksOver_1

HolonResearchTower_2F_EventScript_FabaWalksOver_4:
# 137 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_0x8004, 9
	goto_if_eq HolonResearchTower_2F_EventScript_FabaWalksOver_16
# 140 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement LOCALID_HOLON_FABA, HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_4
HolonResearchTower_2F_EventScript_FabaWalksOver_15:
# 142 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_1
	goto HolonResearchTower_2F_EventScript_FabaWalksOver_1

HolonResearchTower_2F_EventScript_FabaWalksOver_5:
# 144 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_0x8004, 9
	goto_if_eq HolonResearchTower_2F_EventScript_FabaWalksOver_20
# 147 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement LOCALID_HOLON_FABA, HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_6
HolonResearchTower_2F_EventScript_FabaWalksOver_19:
# 149 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_1
	goto HolonResearchTower_2F_EventScript_FabaWalksOver_1

HolonResearchTower_2F_EventScript_FabaWalksOver_6:
# 151 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement LOCALID_HOLON_FABA, HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_7
# 152 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement OBJ_EVENT_ID_PLAYER, HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_8
	goto HolonResearchTower_2F_EventScript_FabaWalksOver_1

HolonResearchTower_2F_EventScript_FabaWalksOver_12:
# 130 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_0x8005, 5
	goto_if_eq HolonResearchTower_2F_EventScript_FabaWalksOver_2
	goto HolonResearchTower_2F_EventScript_FabaWalksOver_11

HolonResearchTower_2F_EventScript_FabaWalksOver_16:
# 138 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement LOCALID_HOLON_FABA, HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_3
	goto HolonResearchTower_2F_EventScript_FabaWalksOver_15

HolonResearchTower_2F_EventScript_FabaWalksOver_20:
# 145 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement LOCALID_HOLON_FABA, HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_5
	goto HolonResearchTower_2F_EventScript_FabaWalksOver_19


HolonResearchTower_2F_EventScript_Faba::
# 164 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_HOLON_TOWER, 4
	goto_if_lt HolonResearchTower_2F_EventScript_Faba_2
# 168 "data/maps/HolonResearchTower_2F/scripts.pory"
	trainerbattle_single TRAINER_HOLON_FABA, HolonResearchTower_2F_Text_FabaRematchIntro, HolonResearchTower_2F_Text_FabaDefeat, HolonResearchTower_2F_EventScript_FabaDefeated
	end

HolonResearchTower_2F_EventScript_Faba_2:
# 165 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_EventScript_Faba_Text_0, MSGBOX_NPC
	end


HolonResearchTower_2F_EventScript_FabaDefeated::
# 175 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_FabaPost, MSGBOX_DEFAULT
# 176 "data/maps/HolonResearchTower_2F/scripts.pory"
	closemessage
# 177 "data/maps/HolonResearchTower_2F/scripts.pory"
	playse SE_BALL_OPEN
# 178 "data/maps/HolonResearchTower_2F/scripts.pory"
	waitse
# 179 "data/maps/HolonResearchTower_2F/scripts.pory"
	playmoncry SPECIES_HYPNO, CRY_MODE_NORMAL
# 180 "data/maps/HolonResearchTower_2F/scripts.pory"
	waitmoncry
# 181 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_EventScript_FabaDefeated_Text_0, MSGBOX_DEFAULT
# 182 "data/maps/HolonResearchTower_2F/scripts.pory"
	closemessage
# 183 "data/maps/HolonResearchTower_2F/scripts.pory"
	playse SE_M_TELEPORT
# 184 "data/maps/HolonResearchTower_2F/scripts.pory"
	applymovement LOCALID_HOLON_FABA, HolonResearchTower_2F_EventScript_FabaDefeated_Movement_0
# 185 "data/maps/HolonResearchTower_2F/scripts.pory"
	waitmovement 0
# 186 "data/maps/HolonResearchTower_2F/scripts.pory"
	setflag FLAG_HOLON_FABA_DEFEATED
# 187 "data/maps/HolonResearchTower_2F/scripts.pory"
	setflag FLAG_HOLON_POWER_SPOTS_HEALED
# 188 "data/maps/HolonResearchTower_2F/scripts.pory"
	fadescreenswapbuffers FADE_TO_WHITE
# 189 "data/maps/HolonResearchTower_2F/scripts.pory"
	removeobject LOCALID_HOLON_FABA
# 190 "data/maps/HolonResearchTower_2F/scripts.pory"
	fadescreenswapbuffers FADE_FROM_WHITE
# 191 "data/maps/HolonResearchTower_2F/scripts.pory"
	releaseall
	end


HolonResearchTower_2F_EventScript_Sphere::
# 212 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, HolonResearchTower_2F_EventScript_Sphere_1
# 212 "data/maps/HolonResearchTower_2F/scripts.pory"
	compare VAR_HOLON_TOWER, 4
	goto_if_ge HolonResearchTower_2F_EventScript_Sphere_1
# 215 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_EventScript_Sphere_Text_1, MSGBOX_SIGN
	return

HolonResearchTower_2F_EventScript_Sphere_1:
# 213 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_EventScript_Sphere_Text_0, MSGBOX_SIGN
	return


HolonResearchTower_2F_EventScript_Grate::
# 220 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_EventScript_Grate_Text_0, MSGBOX_SIGN
	return


HolonResearchTower_2F_EventScript_Books::
# 224 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_EventScript_Books_Text_0, MSGBOX_SIGN
	return


HolonResearchTower_2F_EventScript_Researcher1::
# 228 "data/maps/HolonResearchTower_2F/scripts.pory"
	trainerbattle_single TRAINER_HOLON_TOBIAS, HolonResearchTower_2F_Text_Researcher1Intro, HolonResearchTower_2F_Text_Researcher1Defeat
# 229 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, HolonResearchTower_2F_EventScript_Researcher1_1
# 232 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_Researcher1Post, MSGBOX_AUTOCLOSE
	return

HolonResearchTower_2F_EventScript_Researcher1_1:
# 230 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_EventScript_Researcher1_Text_0, MSGBOX_AUTOCLOSE
	return


HolonResearchTower_2F_EventScript_Researcher2::
# 249 "data/maps/HolonResearchTower_2F/scripts.pory"
	trainerbattle_single TRAINER_HOLON_KENJI, HolonResearchTower_2F_Text_Researcher2Intro, HolonResearchTower_2F_Text_Researcher2Defeat
# 250 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, HolonResearchTower_2F_EventScript_Researcher2_1
# 253 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_Researcher2Post, MSGBOX_AUTOCLOSE
	return

HolonResearchTower_2F_EventScript_Researcher2_1:
# 251 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_EventScript_Researcher2_Text_0, MSGBOX_AUTOCLOSE
	return


HolonResearchTower_2F_EventScript_Npc::
# 271 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, HolonResearchTower_2F_EventScript_Npc_1
# 274 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_EventScript_Npc_Text_1, MSGBOX_NPC
	return

HolonResearchTower_2F_EventScript_Npc_1:
# 272 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_EventScript_Npc_Text_0, MSGBOX_NPC
	return


HolonResearchTower_2F_EventScript_Researcher3::
# 279 "data/maps/HolonResearchTower_2F/scripts.pory"
	trainerbattle_single TRAINER_HOLON_IVO, HolonResearchTower_2F_Text_Researcher3Intro, HolonResearchTower_2F_Text_Researcher3Defeat
# 280 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_set FLAG_HOLON_FABA_DEFEATED, HolonResearchTower_2F_EventScript_Researcher3_1
# 283 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_Researcher3Post, MSGBOX_AUTOCLOSE
	return

HolonResearchTower_2F_EventScript_Researcher3_1:
# 281 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_EventScript_Researcher3_Text_0, MSGBOX_AUTOCLOSE
	return


# 299 "data/maps/HolonResearchTower_2F/scripts.pory"

# 300 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_HeadOfResearch::
# 301 "data/maps/HolonResearchTower_2F/scripts.pory"
	lock
# 302 "data/maps/HolonResearchTower_2F/scripts.pory"
	faceplayer
# 303 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_set FLAG_HOLON_RECEIVED_EEVEE, HolonResearchTower_2F_EventScript_HeadAfter
# 304 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_unset FLAG_HOLON_FABA_DEFEATED, HolonResearchTower_2F_EventScript_HeadNotNow
# 305 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_HeadOffer, MSGBOX_YESNO
# 306 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_eq VAR_RESULT, NO, HolonResearchTower_2F_EventScript_HeadDeclined
# 307 "data/maps/HolonResearchTower_2F/scripts.pory"
	@ TODO(delta): SPECIES_EEVEE -> SPECIES_EEVEE_DELTA (Eevee-δ gift, Lv 50)
# 308 "data/maps/HolonResearchTower_2F/scripts.pory"
	setvar VAR_TEMP_TRANSFERRED_SPECIES, SPECIES_EEVEE_DELTA
# 309 "data/maps/HolonResearchTower_2F/scripts.pory"
	givemon SPECIES_EEVEE_DELTA, 50
# 310 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PARTY, HolonResearchTower_2F_EventScript_EeveeParty
# 311 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_eq VAR_RESULT, MON_GIVEN_TO_PC, HolonResearchTower_2F_EventScript_EeveePC
# 312 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto Common_EventScript_NoMoreRoomForPokemon
# 313 "data/maps/HolonResearchTower_2F/scripts.pory"
	end
# 314 "data/maps/HolonResearchTower_2F/scripts.pory"

# 315 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_EeveeParty::
# 316 "data/maps/HolonResearchTower_2F/scripts.pory"
	call HolonResearchTower_2F_EventScript_EeveeFanfare
# 317 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
# 318 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_eq VAR_RESULT, NO, HolonResearchTower_2F_EventScript_EeveeDone
# 319 "data/maps/HolonResearchTower_2F/scripts.pory"
	call Common_EventScript_GetGiftMonPartySlot
# 320 "data/maps/HolonResearchTower_2F/scripts.pory"
	call Common_EventScript_NameReceivedPartyMon
# 321 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto HolonResearchTower_2F_EventScript_EeveeDone
# 322 "data/maps/HolonResearchTower_2F/scripts.pory"
	end
# 323 "data/maps/HolonResearchTower_2F/scripts.pory"

# 324 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_EeveePC::
# 325 "data/maps/HolonResearchTower_2F/scripts.pory"
	call HolonResearchTower_2F_EventScript_EeveeFanfare
# 326 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox gText_NicknameThisPokemon, MSGBOX_YESNO
# 327 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto_if_eq VAR_RESULT, NO, HolonResearchTower_2F_EventScript_EeveeToPC
# 328 "data/maps/HolonResearchTower_2F/scripts.pory"
	call Common_EventScript_NameReceivedBoxMon
# 329 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto HolonResearchTower_2F_EventScript_EeveeToPC
# 330 "data/maps/HolonResearchTower_2F/scripts.pory"
	end
# 331 "data/maps/HolonResearchTower_2F/scripts.pory"

# 332 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_EeveeToPC::
# 333 "data/maps/HolonResearchTower_2F/scripts.pory"
	call Common_EventScript_TransferredToPC
# 334 "data/maps/HolonResearchTower_2F/scripts.pory"
	goto HolonResearchTower_2F_EventScript_EeveeDone
# 335 "data/maps/HolonResearchTower_2F/scripts.pory"
	end
# 336 "data/maps/HolonResearchTower_2F/scripts.pory"

# 337 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_EeveeFanfare::
# 338 "data/maps/HolonResearchTower_2F/scripts.pory"
	bufferspeciesname STR_VAR_1, SPECIES_EEVEE_DELTA
# 339 "data/maps/HolonResearchTower_2F/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 340 "data/maps/HolonResearchTower_2F/scripts.pory"
	message HolonResearchTower_2F_Text_ReceivedEevee
# 341 "data/maps/HolonResearchTower_2F/scripts.pory"
	waitmessage
# 342 "data/maps/HolonResearchTower_2F/scripts.pory"
	waitfanfare
# 343 "data/maps/HolonResearchTower_2F/scripts.pory"
	return
# 344 "data/maps/HolonResearchTower_2F/scripts.pory"

# 345 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_EeveeDone::
# 346 "data/maps/HolonResearchTower_2F/scripts.pory"
	setflag FLAG_HOLON_RECEIVED_EEVEE
# 347 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_HeadAfter, MSGBOX_DEFAULT
# 348 "data/maps/HolonResearchTower_2F/scripts.pory"
	release
# 349 "data/maps/HolonResearchTower_2F/scripts.pory"
	end
# 350 "data/maps/HolonResearchTower_2F/scripts.pory"

# 351 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_HeadDeclined::
# 352 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_HeadDeclined, MSGBOX_DEFAULT
# 353 "data/maps/HolonResearchTower_2F/scripts.pory"
	release
# 354 "data/maps/HolonResearchTower_2F/scripts.pory"
	end
# 355 "data/maps/HolonResearchTower_2F/scripts.pory"

# 356 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_HeadAfter::
# 357 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_HeadAfter, MSGBOX_DEFAULT
# 358 "data/maps/HolonResearchTower_2F/scripts.pory"
	release
# 359 "data/maps/HolonResearchTower_2F/scripts.pory"
	end
# 360 "data/maps/HolonResearchTower_2F/scripts.pory"

# 361 "data/maps/HolonResearchTower_2F/scripts.pory"
@ Wavebreak Voyages: the Eevee-delta gift waits until Faba is beaten.
# 362 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_HeadNotNow::
# 363 "data/maps/HolonResearchTower_2F/scripts.pory"
	msgbox HolonResearchTower_2F_Text_HeadNotNow, MSGBOX_DEFAULT
# 364 "data/maps/HolonResearchTower_2F/scripts.pory"
	release
# 365 "data/maps/HolonResearchTower_2F/scripts.pory"
	end

# 110 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_MachineC_Movement_0:
# 110 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_down
# 110 "data/maps/HolonResearchTower_2F/scripts.pory"
	emote_exclamation_mark
	step_end

# 131 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_0:
# 131 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 131 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 131 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 131 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 131 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_right
	step_end

# 132 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_1:
# 132 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_left
	step_end

# 134 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_2:
# 134 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 134 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 134 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 134 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_down
# 134 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 134 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_right
	step_end

# 138 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_3:
# 138 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 138 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 138 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 138 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_up
# 138 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 138 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 138 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_right
	step_end

# 140 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_4:
# 140 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 140 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 140 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 140 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_up
# 140 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 140 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 140 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 140 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_right
	step_end

# 145 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_5:
# 145 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 145 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 145 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 145 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_down
# 145 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_down
# 145 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 145 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 145 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_right
	step_end

# 147 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_6:
# 147 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 147 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 147 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 147 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_down
# 147 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_down
# 147 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 147 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 147 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 147 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_right
	step_end

# 151 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_7:
# 151 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 151 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 151 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 151 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_up
# 151 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 151 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 151 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 151 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 151 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 151 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_down
	step_end

# 152 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_8:
# 152 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_up
	step_end

# 154 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_9:
# 154 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 154 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 154 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 154 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_up
# 154 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 154 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 154 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 154 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 154 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 154 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_right
# 154 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_down
# 154 "data/maps/HolonResearchTower_2F/scripts.pory"
	walk_down
# 154 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_left
	step_end

# 155 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_FabaWalksOver_Movement_10:
# 155 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_right
	step_end

# 184 "data/maps/HolonResearchTower_2F/scripts.pory"
HolonResearchTower_2F_EventScript_FabaDefeated_Movement_0:
# 184 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_left
# 184 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_up
# 184 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_right
# 184 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_down
# 184 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_left
# 184 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_up
# 184 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_right
# 184 "data/maps/HolonResearchTower_2F/scripts.pory"
	face_down
	step_end

HolonResearchTower_2F_EventScript_SwitchedOff_Text_0:
# 39 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "The machine wound down. Its cables\n"
	.string "went dark.$"

HolonResearchTower_2F_EventScript_MachineC_Text_0:
# 112 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Faba: The sphere... It's gone dark!\p"
	.string "Who's been touching my machines?!$"

HolonResearchTower_2F_EventScript_Faba_Text_0:
# 165 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Faba: Do you mind? I'm working. Don't\n"
	.string "touch anything, tourist.$"

HolonResearchTower_2F_EventScript_FabaDefeated_Text_0:
# 181 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Faba: Hypno, Teleport!$"

HolonResearchTower_2F_EventScript_Sphere_Text_0:
# 213 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "A stone sphere, sitting in Faba's\n"
	.string "machine. It's gone dark. It could be any\l"
	.string "old stone now.$"

HolonResearchTower_2F_EventScript_Sphere_Text_1:
# 215 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "A stone sphere, sitting in Faba's\n"
	.string "machine. It glows with the Power Spots'\l"
	.string "energy.$"

HolonResearchTower_2F_EventScript_Grate_Text_0:
# 220 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Through the grate, a cable runs down\n"
	.string "into the ground.$"

HolonResearchTower_2F_EventScript_Books_Text_0:
# 224 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Faba's books. Every one of them has his\n"
	.string "name on the spine.$"

HolonResearchTower_2F_EventScript_Researcher1_Text_0:
# 230 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "The machines are off. Our Delta\n"
	.string "research will slow down without that\l"
	.string "energy... Maybe that's for the best.$"

HolonResearchTower_2F_EventScript_Researcher2_Text_0:
# 251 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Faba's gone and the machines are quiet.\n"
	.string "The farmers should see their fields\l"
	.string "green up again soon.$"

HolonResearchTower_2F_EventScript_Npc_Text_0:
# 272 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "The machines are all off. Faba never\n"
	.string "told us how much he was really drawing.$"

HolonResearchTower_2F_EventScript_Npc_Text_1:
# 274 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Faba had the cables run across the\n"
	.string "floor, so we could admire them. Each one\l"
	.string "carries power from one machine into the\l"
	.string "next.$"

HolonResearchTower_2F_EventScript_Researcher3_Text_0:
# 281 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Faba's gone? Then who signs my\n"
	.string "timesheet?$"

HolonResearchTower_2F_Text_MachineOff::
# 42 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "The round machine is silent. Its switch\n"
	.string "is down.$"

HolonResearchTower_2F_Text_MachineAsk::
# 46 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "A round machine, humming with stored\n"
	.string "power. There's a switch on its side.\p"
	.string "Switch it off?$"

HolonResearchTower_2F_Text_MachineStuck::
# 50 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "A round machine, humming with stored\n"
	.string "power. There's a switch on its side.\p"
	.string "It won't move while power is still coming\n"
	.string "in down a cable.$"

HolonResearchTower_2F_Text_FabaIntro::
# 195 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "You! Do you know what you've just\n"
	.string "switched off?\p"
	.string "Every Power Spot on Holon flowed into\n"
	.string "those machines. With that energy, my\l"
	.string "Delta Pokémon would have rivalled any\l"
	.string "legend!\p"
	.string "I am Holon Leader Faba, and I'll have\n"
	.string "them running again before you're out of\l"
	.string "the door!$"

HolonResearchTower_2F_Text_FabaRematchIntro::
# 199 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Back again? The machines stay off until\n"
	.string "I've dealt with you, then they go\l"
	.string "straight back on!$"

HolonResearchTower_2F_Text_FabaDefeat::
# 203 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Impossible! My calculations were\n"
	.string "flawless!$"

HolonResearchTower_2F_Text_FabaPost::
# 207 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Fine! Keep your Power Spots! They'll\n"
	.string "take years to fill again anyway.\p"
	.string "But I'm not finished. Holon WILL\n"
	.string "remember Faba!$"

HolonResearchTower_2F_Text_Researcher1Intro::
# 236 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Authorised staff only past this point!$"

HolonResearchTower_2F_Text_Researcher1Defeat::
# 240 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "I suppose you've earned a look.$"

HolonResearchTower_2F_Text_Researcher1Post::
# 244 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Every machine on this floor draws from\n"
	.string "one of the lake's pillars.$"

HolonResearchTower_2F_Text_Researcher2Intro::
# 257 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Want to see what a Delta Pokémon can do\n"
	.string "on a full charge?$"

HolonResearchTower_2F_Text_Researcher2Defeat::
# 261 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Overloaded... and I lost anyway.$"

HolonResearchTower_2F_Text_Researcher2Post::
# 265 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Our head of research says the drain is\n"
	.string "temporary. The farmers don't believe\l"
	.string "her.$"

HolonResearchTower_2F_Text_Researcher3Intro::
# 287 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Hands off that machine! Faba checks\n"
	.string "the readings every hour!$"

HolonResearchTower_2F_Text_Researcher3Defeat::
# 291 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "He's going to see that dip on the\n"
	.string "chart...$"

HolonResearchTower_2F_Text_Researcher3Post::
# 295 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "That machine's been running flat out\n"
	.string "since the day Faba arrived.$"

HolonResearchTower_2F_Text_HeadNotNow::
# 368 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "I'm the head of research here. Forgive\n"
	.string "me, I can't think about anything but\l"
	.string "those machines right now.\p"
	.string "Faba is draining every Power Spot on\n"
	.string "Holon, and he won't listen to a word I\l"
	.string "say.\p"
	.string "If someone could stop him... I'd have\n"
	.string "something to give them.$"

HolonResearchTower_2F_Text_HeadOffer::
# 372 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "You stopped Faba! Teleported... He\n"
	.string "could be anywhere by now.\p"
	.string "Still, the Power Spots can finally\n"
	.string "recover. Thank you.\p"
	.string "You've come a long way to see Holon, and\n"
	.string "I have something for you.\p"
	.string "This Eevee was born right beside the\n"
	.string "Power Spot. Its type shifted as it grew.\l"
	.string "A Delta Species!\p"
	.string "We can't give it the attention it\n"
	.string "deserves. Would you take care of it?$"

HolonResearchTower_2F_Text_HeadDeclined::
# 376 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "I see. If you change your mind, I'll be\n"
	.string "here.$"

HolonResearchTower_2F_Text_HeadAfter::
# 380 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "Delta Species are proof of how much\n"
	.string "power sleeps under Holon. Raise that\l"
	.string "Eevee well.\p"
	.string "I'm going through Faba's papers.\n"
	.string "Somebody was paying for all of this.\l"
	.string "I've an old friend across the sea who\l"
	.string "might know whose stamp it is, so I'll\l"
	.string "send them on.$"

HolonResearchTower_2F_Text_ReceivedEevee::
# 384 "data/maps/HolonResearchTower_2F/scripts.pory"
	.string "{PLAYER} received {STR_VAR_1}!$"
