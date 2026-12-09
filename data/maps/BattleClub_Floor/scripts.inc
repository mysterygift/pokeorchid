BattleClub_Floor_MapScripts::
# 3 "data/maps/BattleClub_Floor/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleClub_EventScript_FloorOnTransition
# 4 "data/maps/BattleClub_Floor/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, BattleClub_Floor_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

BattleClub_Floor_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 5 "data/maps/BattleClub_Floor/scripts.pory"
	map_script_2 VAR_TEMP_0, 0, BattleClub_EventScript_Night
	.2byte 0

