BattleSpire_Floor04_MapScripts::
# 3 "data/maps/BattleSpire_Floor04/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleSpire_EventScript_FloorOnTransition
	.byte 0


BattleSpire_Floor04_EventScript_Pad1_4_6::
# 7 "data/maps/BattleSpire_Floor04/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 8 "data/maps/BattleSpire_Floor04/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_04, 16, 17
	return


BattleSpire_Floor04_EventScript_Pad1_16_17::
# 12 "data/maps/BattleSpire_Floor04/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 13 "data/maps/BattleSpire_Floor04/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_04, 4, 6
	return


BattleSpire_Floor04_EventScript_Pad2_17_6::
# 17 "data/maps/BattleSpire_Floor04/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 18 "data/maps/BattleSpire_Floor04/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_04, 2, 10
	return


BattleSpire_Floor04_EventScript_Pad2_2_10::
# 22 "data/maps/BattleSpire_Floor04/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 23 "data/maps/BattleSpire_Floor04/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_04, 17, 6
	return


BattleSpire_Floor04_EventScript_Pad3_11_16::
# 27 "data/maps/BattleSpire_Floor04/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 28 "data/maps/BattleSpire_Floor04/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_04, 2, 17
	return


BattleSpire_Floor04_EventScript_Pad3_2_17::
# 32 "data/maps/BattleSpire_Floor04/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 33 "data/maps/BattleSpire_Floor04/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_04, 11, 16
	return


BattleSpire_Floor04_EventScript_SpotA::
# 37 "data/maps/BattleSpire_Floor04/scripts.pory"
	lockall
# 38 "data/maps/BattleSpire_Floor04/scripts.pory"
	setvar VAR_0x8004, 0
# 39 "data/maps/BattleSpire_Floor04/scripts.pory"
	applymovement 2, Common_Movement_ExclamationMark
# 40 "data/maps/BattleSpire_Floor04/scripts.pory"
	waitmovement 0
# 41 "data/maps/BattleSpire_Floor04/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
# 42 "data/maps/BattleSpire_Floor04/scripts.pory"
	waitmovement 0
# 43 "data/maps/BattleSpire_Floor04/scripts.pory"
	goto BattleSpire_EventScript_ClimberBattle
	return


BattleSpire_Floor04_EventScript_SpotB::
# 47 "data/maps/BattleSpire_Floor04/scripts.pory"
	lockall
# 48 "data/maps/BattleSpire_Floor04/scripts.pory"
	setvar VAR_0x8004, 1
# 49 "data/maps/BattleSpire_Floor04/scripts.pory"
	applymovement 3, Common_Movement_ExclamationMark
# 50 "data/maps/BattleSpire_Floor04/scripts.pory"
	waitmovement 0
# 51 "data/maps/BattleSpire_Floor04/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_FaceDown
# 52 "data/maps/BattleSpire_Floor04/scripts.pory"
	waitmovement 0
# 53 "data/maps/BattleSpire_Floor04/scripts.pory"
	goto BattleSpire_EventScript_ClimberBattle
	return

