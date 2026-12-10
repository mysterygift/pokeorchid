BattleMarket_Floor_MapScripts::
# 3 "data/maps/BattleMarket_Floor/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleMarket_EventScript_FloorOnTransition
# 4 "data/maps/BattleMarket_Floor/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleMarket_Floor_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BattleMarket_Floor_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 5 "data/maps/BattleMarket_Floor/scripts.pory"
	map_script_2 VAR_TEMP_0, 0, BattleMarket_EventScript_Arrive
	.2byte 0

