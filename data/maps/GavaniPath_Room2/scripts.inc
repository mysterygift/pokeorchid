GavaniPath_Room2_MapScripts::
# 2 "data/maps/GavaniPath_Room2/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, GavaniPath_Room2_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

GavaniPath_Room2_MapScripts_MAP_SCRIPT_ON_LOAD:
# 3 "data/maps/GavaniPath_Room2/scripts.pory"
	special GavaniPath_SetCrystals
	end


GavaniPath_Room2_EventScript_Tarek::
# 9 "data/maps/GavaniPath_Room2/scripts.pory"
	trainerbattle_single TRAINER_TAREK, GavaniPath_Room2_Text_TarekIntro, GavaniPath_Room2_Text_TarekDefeat
# 10 "data/maps/GavaniPath_Room2/scripts.pory"
	msgbox GavaniPath_Room2_Text_TarekPost, MSGBOX_AUTOCLOSE
	return


GavaniPath_Room2_Text_TarekIntro::
# 13 "data/maps/GavaniPath_Room2/scripts.pory"
	.string "Every morning I punch the red wall,\n"
	.string "Outsider. Every morning it wins. You\l"
	.string "look softer.$"

GavaniPath_Room2_Text_TarekDefeat::
# 17 "data/maps/GavaniPath_Room2/scripts.pory"
	.string "Back to the wall.$"

GavaniPath_Room2_Text_TarekPost::
# 21 "data/maps/GavaniPath_Room2/scripts.pory"
	.string "Look before you jump off a ledge. You\n"
	.string "can get back up, but it's a long walk,\l"
	.string "and I'll see you do it.$"
