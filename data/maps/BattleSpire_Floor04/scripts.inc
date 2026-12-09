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

