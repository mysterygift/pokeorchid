BattleSpire_Floor02_MapScripts::
# 3 "data/maps/BattleSpire_Floor02/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleSpire_EventScript_FloorOnTransition
	.byte 0


BattleSpire_Floor02_EventScript_SpotA::
# 7 "data/maps/BattleSpire_Floor02/scripts.pory"
	lockall
# 8 "data/maps/BattleSpire_Floor02/scripts.pory"
	setvar VAR_0x8004, 0
# 9 "data/maps/BattleSpire_Floor02/scripts.pory"
	applymovement 2, Common_Movement_ExclamationMark
# 10 "data/maps/BattleSpire_Floor02/scripts.pory"
	waitmovement 0
# 11 "data/maps/BattleSpire_Floor02/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
# 12 "data/maps/BattleSpire_Floor02/scripts.pory"
	waitmovement 0
# 13 "data/maps/BattleSpire_Floor02/scripts.pory"
	goto BattleSpire_EventScript_ClimberBattle
	return


BattleSpire_Floor02_EventScript_SpotB::
# 17 "data/maps/BattleSpire_Floor02/scripts.pory"
	lockall
# 18 "data/maps/BattleSpire_Floor02/scripts.pory"
	setvar VAR_0x8004, 1
# 19 "data/maps/BattleSpire_Floor02/scripts.pory"
	applymovement 3, Common_Movement_ExclamationMark
# 20 "data/maps/BattleSpire_Floor02/scripts.pory"
	waitmovement 0
# 21 "data/maps/BattleSpire_Floor02/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_FaceRight
# 22 "data/maps/BattleSpire_Floor02/scripts.pory"
	waitmovement 0
# 23 "data/maps/BattleSpire_Floor02/scripts.pory"
	goto BattleSpire_EventScript_ClimberBattle
	return

