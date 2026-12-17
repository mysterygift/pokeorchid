SixIsland_GreenPath_MapScripts::
# 3 "data/maps/SixIsland_GreenPath/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SixIsland_GreenPath_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

SixIsland_GreenPath_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/SixIsland_GreenPath/scripts.pory"
	clearflag FLAG_SEVII_PATTERN_NIGHT
	return


SixIsland_GreenPath_EventScript_WestSign::
# 10 "data/maps/SixIsland_GreenPath/scripts.pory"
	msgbox SixIsland_GreenPath_EventScript_WestSign_Text_0, MSGBOX_SIGN
	return


SixIsland_GreenPath_EventScript_EastSign::
# 15 "data/maps/SixIsland_GreenPath/scripts.pory"
	msgbox SixIsland_GreenPath_EventScript_EastSign_Text_0, MSGBOX_SIGN
	return


SixIsland_GreenPath_EventScript_Oswin::
# 20 "data/maps/SixIsland_GreenPath/scripts.pory"
	trainerbattle_single TRAINER_OSWIN, SixIsland_GreenPath_Text_OswinIntro, SixIsland_GreenPath_Text_OswinDefeat
# 21 "data/maps/SixIsland_GreenPath/scripts.pory"
	msgbox SixIsland_GreenPath_EventScript_Oswin_Text_0, MSGBOX_AUTOCLOSE
	end


SixIsland_GreenPath_EventScript_WestSign_Text_0:
# 10 "data/maps/SixIsland_GreenPath/scripts.pory"
	.string "GREEN PATH\n"
	.string "Pattern Bush ahead. Outcast Island by\l"
	.string "sea, to the north.$"

SixIsland_GreenPath_EventScript_EastSign_Text_0:
# 15 "data/maps/SixIsland_GreenPath/scripts.pory"
	.string "GREEN PATH\n"
	.string "Pattern Bush ahead.$"

SixIsland_GreenPath_EventScript_Oswin_Text_0:
# 21 "data/maps/SixIsland_GreenPath/scripts.pory"
	.string "People ask how I got out here. My\n"
	.string "Slowking swam, and I sat. It took most\l"
	.string "of a week. We had a lovely time.$"

SixIsland_GreenPath_Text_OswinIntro::
# 25 "data/maps/SixIsland_GreenPath/scripts.pory"
	.string "I foresaw a visitor. I've foreseen one\n"
	.string "every day since May, to be fair, and this\l"
	.string "is the first time I've been right!$"

SixIsland_GreenPath_Text_OswinDefeat::
# 29 "data/maps/SixIsland_GreenPath/scripts.pory"
	.string "I didn't foresee that bit.$"
