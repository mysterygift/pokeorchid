BattleSpire_Floor03_MapScripts::
# 3 "data/maps/BattleSpire_Floor03/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleSpire_EventScript_FloorOnTransition
	.byte 0


BattleSpire_Floor03_EventScript_Pad1_2_4::
# 7 "data/maps/BattleSpire_Floor03/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 8 "data/maps/BattleSpire_Floor03/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_03, 14, 15
	return


BattleSpire_Floor03_EventScript_Pad1_14_15::
# 12 "data/maps/BattleSpire_Floor03/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 13 "data/maps/BattleSpire_Floor03/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_03, 2, 4
	return


BattleSpire_Floor03_EventScript_Pad2_8_9::
# 17 "data/maps/BattleSpire_Floor03/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 18 "data/maps/BattleSpire_Floor03/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_03, 16, 15
	return


BattleSpire_Floor03_EventScript_Pad2_16_15::
# 22 "data/maps/BattleSpire_Floor03/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 23 "data/maps/BattleSpire_Floor03/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_03, 8, 9
	return


BattleSpire_Floor03_EventScript_Pad3_2_15::
# 27 "data/maps/BattleSpire_Floor03/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 28 "data/maps/BattleSpire_Floor03/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_03, 15, 17
	return


BattleSpire_Floor03_EventScript_Pad3_15_17::
# 32 "data/maps/BattleSpire_Floor03/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 33 "data/maps/BattleSpire_Floor03/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_03, 2, 15
	return


BattleSpire_Floor03_EventScript_Pad4_9_3::
# 37 "data/maps/BattleSpire_Floor03/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 38 "data/maps/BattleSpire_Floor03/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_03, 10, 9
	return


BattleSpire_Floor03_EventScript_Pad4_10_9::
# 42 "data/maps/BattleSpire_Floor03/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 43 "data/maps/BattleSpire_Floor03/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_03, 9, 3
	return


BattleSpire_Floor03_EventScript_Pad5_9_5::
# 47 "data/maps/BattleSpire_Floor03/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 48 "data/maps/BattleSpire_Floor03/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_03, 15, 9
	return


BattleSpire_Floor03_EventScript_Pad5_15_9::
# 52 "data/maps/BattleSpire_Floor03/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 53 "data/maps/BattleSpire_Floor03/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_03, 9, 5
	return


BattleSpire_Floor03_EventScript_Pad6_15_4::
# 57 "data/maps/BattleSpire_Floor03/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 58 "data/maps/BattleSpire_Floor03/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_03, 15, 11
	return


BattleSpire_Floor03_EventScript_Pad6_15_11::
# 62 "data/maps/BattleSpire_Floor03/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 63 "data/maps/BattleSpire_Floor03/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_03, 15, 4
	return


BattleSpire_Floor03_EventScript_Pad7_2_9::
# 67 "data/maps/BattleSpire_Floor03/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 68 "data/maps/BattleSpire_Floor03/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_03, 9, 11
	return


BattleSpire_Floor03_EventScript_Pad7_9_11::
# 72 "data/maps/BattleSpire_Floor03/scripts.pory"
	call BattleSpire_EventScript_PadOut
# 73 "data/maps/BattleSpire_Floor03/scripts.pory"
	warpteleport MAP_BATTLE_SPIRE_FLOOR_03, 2, 9
	return


BattleSpire_Floor03_EventScript_SpotA::
# 77 "data/maps/BattleSpire_Floor03/scripts.pory"
	lockall
# 78 "data/maps/BattleSpire_Floor03/scripts.pory"
	setvar VAR_0x8004, 0
# 79 "data/maps/BattleSpire_Floor03/scripts.pory"
	applymovement 2, Common_Movement_ExclamationMark
# 80 "data/maps/BattleSpire_Floor03/scripts.pory"
	waitmovement 0
# 81 "data/maps/BattleSpire_Floor03/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_FaceUp
# 82 "data/maps/BattleSpire_Floor03/scripts.pory"
	waitmovement 0
# 83 "data/maps/BattleSpire_Floor03/scripts.pory"
	goto BattleSpire_EventScript_ClimberBattle
	return


BattleSpire_Floor03_EventScript_SpotB::
# 87 "data/maps/BattleSpire_Floor03/scripts.pory"
	lockall
# 88 "data/maps/BattleSpire_Floor03/scripts.pory"
	setvar VAR_0x8004, 1
# 89 "data/maps/BattleSpire_Floor03/scripts.pory"
	applymovement 3, Common_Movement_ExclamationMark
# 90 "data/maps/BattleSpire_Floor03/scripts.pory"
	waitmovement 0
# 91 "data/maps/BattleSpire_Floor03/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_FaceLeft
# 92 "data/maps/BattleSpire_Floor03/scripts.pory"
	waitmovement 0
# 93 "data/maps/BattleSpire_Floor03/scripts.pory"
	goto BattleSpire_EventScript_ClimberBattle
	return

