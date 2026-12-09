BattleGarden_Court_MapScripts::
# 3 "data/maps/BattleGarden_Court/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleGarden_EventScript_CourtOnTransition
# 4 "data/maps/BattleGarden_Court/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleGarden_Court_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BattleGarden_Court_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 5 "data/maps/BattleGarden_Court/scripts.pory"
	map_script_2 VAR_TEMP_0, 0, BattleGarden_EventScript_Court
	.2byte 0

