Route313_MapScripts::
	.byte 0


Route313_EventScript_Route1::
# 6 "data/maps/Route313/scripts.pory"
	msgbox Route313_EventScript_Route1_Text_0, MSGBOX_NPC
	return


Route313_EventScript_DrWee::
# 11 "data/maps/Route313/scripts.pory"
	trainerbattle_single TRAINER_DR_WEE_ROUTE313, Route313_Text_DrWeeIntro, Route313_Text_DrWeeDefeat
# 12 "data/maps/Route313/scripts.pory"
	msgbox Route313_EventScript_DrWee_Text_0, MSGBOX_AUTOCLOSE
	end


Route313_EventScript_Nadia::
# 25 "data/maps/Route313/scripts.pory"
	trainerbattle_single TRAINER_NADIA_ROUTE313, Route313_Text_NadiaIntro, Route313_Text_NadiaDefeat
# 26 "data/maps/Route313/scripts.pory"
	msgbox Route313_EventScript_Nadia_Text_0, MSGBOX_AUTOCLOSE
	end


Route313_EventScript_Lost::
# 39 "data/maps/Route313/scripts.pory"
	msgbox Route313_EventScript_Lost_Text_0, MSGBOX_NPC
	return


Route313_EventScript_Route1_Text_0:
# 6 "data/maps/Route313/scripts.pory"
	.string "I'm swimming all the way to Pokétopia!\n"
	.string "…Eventually.$"

Route313_EventScript_DrWee_Text_0:
# 12 "data/maps/Route313/scripts.pory"
	.string "This was the rim. The rest of the\n"
	.string "mountain fell in on itself, and then the\l"
	.string "sea came in after it.$"

Route313_EventScript_Nadia_Text_0:
# 26 "data/maps/Route313/scripts.pory"
	.string "The water's warm between the rocks. I\n"
	.string "try not to think about why.$"

Route313_EventScript_Lost_Text_0:
# 39 "data/maps/Route313/scripts.pory"
	.string "I'm heading for Inka City. The sea wall's\n"
	.string "off to the east, isn't it?\p"
	.string "I've been past this rock twice.$"

Route313_Text_DrWeeIntro::
# 16 "data/maps/Route313/scripts.pory"
	.string "Careful! You're standing on a volcano.\n"
	.string "Isn't it marvellous?$"

Route313_Text_DrWeeDefeat::
# 20 "data/maps/Route313/scripts.pory"
	.string "Oh, it's quite dead. I think.$"

Route313_Text_NadiaIntro::
# 30 "data/maps/Route313/scripts.pory"
	.string "These rocks are my favourite place in\n"
	.string "the whole sea!$"

Route313_Text_NadiaDefeat::
# 34 "data/maps/Route313/scripts.pory"
	.string "You swim like you've done this before.$"
