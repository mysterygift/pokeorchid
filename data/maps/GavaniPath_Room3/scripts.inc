GavaniPath_Room3_MapScripts::
# 2 "data/maps/GavaniPath_Room3/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, GavaniPath_Room3_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

GavaniPath_Room3_MapScripts_MAP_SCRIPT_ON_LOAD:
# 3 "data/maps/GavaniPath_Room3/scripts.pory"
	special GavaniPath_SetCrystals
	end


GavaniPath_Room3_EventScript_Leonid::
# 9 "data/maps/GavaniPath_Room3/scripts.pory"
	trainerbattle_single TRAINER_LEONID, GavaniPath_Room3_Text_LeonidIntro, GavaniPath_Room3_Text_LeonidDefeat
# 10 "data/maps/GavaniPath_Room3/scripts.pory"
	msgbox GavaniPath_Room3_Text_LeonidPost, MSGBOX_AUTOCLOSE
	return


GavaniPath_Room3_EventScript_Evander::
# 26 "data/maps/GavaniPath_Room3/scripts.pory"
	trainerbattle_single TRAINER_EVANDER, GavaniPath_Room3_Text_EvanderIntro, GavaniPath_Room3_Text_EvanderDefeat
# 27 "data/maps/GavaniPath_Room3/scripts.pory"
	msgbox GavaniPath_Room3_Text_EvanderPost, MSGBOX_AUTOCLOSE
	return


GavaniPath_Room3_Text_LeonidIntro::
# 13 "data/maps/GavaniPath_Room3/scripts.pory"
	.string "Shh, Outsider. Something past the last\n"
	.string "wall is running in circles, very fast. I\l"
	.string "can feel it in my teeth.$"

GavaniPath_Room3_Text_LeonidDefeat::
# 17 "data/maps/GavaniPath_Room3/scripts.pory"
	.string "It stopped to listen to us!$"

GavaniPath_Room3_Text_LeonidPost::
# 21 "data/maps/GavaniPath_Room3/scripts.pory"
	.string "It's running again. I don't think it ever\n"
	.string "sleeps. I haven't, either.$"

GavaniPath_Room3_Text_EvanderIntro::
# 30 "data/maps/GavaniPath_Room3/scripts.pory"
	.string "Nobody built this place, Outsider.\n"
	.string "Lightning came down for a thousand\l"
	.string "years, and the rock kept some of it.$"

GavaniPath_Room3_Text_EvanderDefeat::
# 34 "data/maps/GavaniPath_Room3/scripts.pory"
	.string "And you kept some of it, too.$"

GavaniPath_Room3_Text_EvanderPost::
# 38 "data/maps/GavaniPath_Room3/scripts.pory"
	.string "The way on is in the north. Red, blue,\n"
	.string "red, blue. I'm old, so I stopped\l"
	.string "counting. You shouldn't.$"
