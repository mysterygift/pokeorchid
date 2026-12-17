QuietCove_SeaCave_MapScripts::
# 3 "data/maps/QuietCove_SeaCave/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, QuietCove_SeaCave_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

QuietCove_SeaCave_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/QuietCove_SeaCave/scripts.pory"
	call ChoiTiksi_EventScript_PlaceCave
	return

