AbyssalRuins_Walk_MapScripts::
# 3 "data/maps/AbyssalRuins_Walk/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, AbyssalRuins_Walk_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

AbyssalRuins_Walk_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/AbyssalRuins_Walk/scripts.pory"
	callnative AbyssalRuins_Scatter
	return


AbyssalRuins_Walk_EventScript_Plaque::
# 9 "data/maps/AbyssalRuins_Walk/scripts.pory"
	lockall
# 10 "data/maps/AbyssalRuins_Walk/scripts.pory"
	msgbox AbyssalRuins_Walk_EventScript_Plaque_Text_0
# 11 "data/maps/AbyssalRuins_Walk/scripts.pory"
	braillemsgbox AbyssalRuins_Braille_Walk
# 12 "data/maps/AbyssalRuins_Walk/scripts.pory"
	releaseall
	return


AbyssalRuins_Walk_EventScript_Current::
# 16 "data/maps/AbyssalRuins_Walk/scripts.pory"
	lockall
# 17 "data/maps/AbyssalRuins_Walk/scripts.pory"
	msgbox AbyssalRuins_Walk_EventScript_Current_Text_0
# 18 "data/maps/AbyssalRuins_Walk/scripts.pory"
	closemessage
# 19 "data/maps/AbyssalRuins_Walk/scripts.pory"
	warpsilent MAP_ABYSSAL_RUINS_WALK, 9, 13
# 20 "data/maps/AbyssalRuins_Walk/scripts.pory"
	waitstate
# 21 "data/maps/AbyssalRuins_Walk/scripts.pory"
	releaseall
	return


# 24 "data/maps/AbyssalRuins_Walk/scripts.pory"

# 25 "data/maps/AbyssalRuins_Walk/scripts.pory"
AbyssalRuins_Braille_Walk:
# 26 "data/maps/AbyssalRuins_Walk/scripts.pory"
	brailleformat 0, 0, 0, 0, 0, 0
# 27 "data/maps/AbyssalRuins_Walk/scripts.pory"
	.braille "UP THREE. LEFT TWO.\n"
# 28 "data/maps/AbyssalRuins_Walk/scripts.pory"
	.braille "UP FOUR. RIGHT FIVE.\n"
# 29 "data/maps/AbyssalRuins_Walk/scripts.pory"
	.braille "UP TWO. LEFT THREE.\n"
# 30 "data/maps/AbyssalRuins_Walk/scripts.pory"
	.braille "UP ONE.$"

AbyssalRuins_Walk_EventScript_Plaque_Text_0:
# 10 "data/maps/AbyssalRuins_Walk/scripts.pory"
	.string "There's writing on the stone, in raised\n"
	.string "dots.$"

AbyssalRuins_Walk_EventScript_Current_Text_0:
# 17 "data/maps/AbyssalRuins_Walk/scripts.pory"
	.string "A current catches you and carries you\n"
	.string "back!$"
