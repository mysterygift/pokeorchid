Route402_MapScripts::
	.byte 0


Route402_EventScript_Sign::
# 5 "data/maps/Route402/scripts.pory"
	msgbox Route402_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


Route402_EventScript_Npc1::
# 9 "data/maps/Route402/scripts.pory"
	msgbox Route402_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


Route402_EventScript_Lenka::
# 13 "data/maps/Route402/scripts.pory"
	trainerbattle_single TRAINER_LENKA, Route402_Text_LenkaIntro, Route402_Text_LenkaDefeat
# 14 "data/maps/Route402/scripts.pory"
	msgbox Route402_Text_LenkaPost, MSGBOX_AUTOCLOSE
	return


Route402_EventScript_Odran::
# 30 "data/maps/Route402/scripts.pory"
	trainerbattle_single TRAINER_ODRAN, Route402_Text_OdranIntro, Route402_Text_OdranDefeat
# 31 "data/maps/Route402/scripts.pory"
	msgbox Route402_Text_OdranPost, MSGBOX_AUTOCLOSE
	return


Route402_EventScript_Sorin::
# 47 "data/maps/Route402/scripts.pory"
	trainerbattle_single TRAINER_SORIN, Route402_Text_SorinIntro, Route402_Text_SorinDefeat
# 48 "data/maps/Route402/scripts.pory"
	msgbox Route402_Text_SorinPost, MSGBOX_AUTOCLOSE
	return


Route402_EventScript_Vesna::
# 64 "data/maps/Route402/scripts.pory"
	trainerbattle_single TRAINER_VESNA, Route402_Text_VesnaIntro, Route402_Text_VesnaDefeat
# 65 "data/maps/Route402/scripts.pory"
	msgbox Route402_Text_VesnaPost, MSGBOX_AUTOCLOSE
	return


Route402_EventScript_Gorran::
# 81 "data/maps/Route402/scripts.pory"
	trainerbattle_single TRAINER_GORRAN, Route402_Text_GorranIntro, Route402_Text_GorranDefeat
# 82 "data/maps/Route402/scripts.pory"
	msgbox Route402_Text_GorranPost, MSGBOX_AUTOCLOSE
	return


Route402_EventScript_Sign_Text_0:
# 5 "data/maps/Route402/scripts.pory"
	.string "Route 402$"

Route402_EventScript_Npc1_Text_0:
# 9 "data/maps/Route402/scripts.pory"
	.string "Mt. Drake starts just north of here,\n"
	.string "Outsider. Its peaks are higher than\l"
	.string "anything in Tosa.$"

Route402_Text_LenkaIntro::
# 17 "data/maps/Route402/scripts.pory"
	.string "You're dressed for the sea, Outsider.\n"
	.string "This sun will eat you. My team eats the\l"
	.string "sun!$"

Route402_Text_LenkaDefeat::
# 21 "data/maps/Route402/scripts.pory"
	.string "Wilted already?$"

Route402_Text_LenkaPost::
# 25 "data/maps/Route402/scripts.pory"
	.string "My Pokémon only get faster in this\n"
	.string "heat. Yours must be tougher than they\l"
	.string "look.$"

Route402_Text_OdranIntro::
# 34 "data/maps/Route402/scripts.pory"
	.string "Every step from here goes up, Outsider.\n"
	.string "Show me your legs!$"

Route402_Text_OdranDefeat::
# 38 "data/maps/Route402/scripts.pory"
	.string "My legs went first.$"

Route402_Text_OdranPost::
# 42 "data/maps/Route402/scripts.pory"
	.string "I run these stairs with a Pokémon on\n"
	.string "each shoulder. It's good for the knees.\l"
	.string "So I'm told.$"

Route402_Text_SorinIntro::
# 51 "data/maps/Route402/scripts.pory"
	.string "No shade, no shop, no shelter. Isn't it\n"
	.string "perfect? Battle me, Outsider!$"

Route402_Text_SorinDefeat::
# 55 "data/maps/Route402/scripts.pory"
	.string "Perfectly beaten!$"

Route402_Text_SorinPost::
# 59 "data/maps/Route402/scripts.pory"
	.string "Torrent's lot went by with crates last\n"
	.string "week. They didn't stop to camp. Who\l"
	.string "comes all this way and doesn't camp?$"

Route402_Text_VesnaIntro::
# 68 "data/maps/Route402/scripts.pory"
	.string "Outsider. I crossed from Ube to fight\n"
	.string "at the foot of the mountain. You'll do.$"

Route402_Text_VesnaDefeat::
# 72 "data/maps/Route402/scripts.pory"
	.string "You did more than do.$"

Route402_Text_VesnaPost::
# 76 "data/maps/Route402/scripts.pory"
	.string "The falls hide a ledge or two. Look up\n"
	.string "when you're on the water, Outsider.$"

Route402_Text_GorranIntro::
# 85 "data/maps/Route402/scripts.pory"
	.string "Those stones were standing before\n"
	.string "anyone here could count, Outsider. I'm\l"
	.string "only standing until I lose!$"

Route402_Text_GorranDefeat::
# 89 "data/maps/Route402/scripts.pory"
	.string "Down I go.$"

Route402_Text_GorranPost::
# 93 "data/maps/Route402/scripts.pory"
	.string "Nobody knows who raised them.\n"
	.string "Everybody knows not to lean on them.$"
