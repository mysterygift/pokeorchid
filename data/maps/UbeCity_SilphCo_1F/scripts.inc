UbeCity_SilphCo_1F_MapScripts::
	.byte 0


UbeCity_SilphCo_1F_EventScript_Sales::
# 5 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	lock
# 6 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	message UbeCity_SilphCo_1F_EventScript_Sales_Text_0
# 7 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	waitmessage
# 8 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	pokemart UbeCity_SilphCo_1F_Mart
# 9 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Sales_Text_1
# 10 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	release
	return


	.align 2
# 13 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
UbeCity_SilphCo_1F_Mart:
# 14 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_QUICK_BALL
# 15 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_DUSK_BALL
# 16 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_TIMER_BALL
# 17 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_REPEAT_BALL
# 18 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_METAL_COAT
# 19 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_PROTECTOR
# 20 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_ELECTIRIZER
# 21 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_MAGMARIZER
# 22 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_DUBIOUS_DISC
# 23 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_REAPER_CLOTH
	.2byte ITEM_NONE

UbeCity_SilphCo_1F_EventScript_Samples::
# 27 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Samples_Text_0, MSGBOX_NPC
	return


UbeCity_SilphCo_1F_EventScript_Worker::
# 31 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Worker_Text_0, MSGBOX_NPC
	return


UbeCity_SilphCo_1F_EventScript_Ball::
# 35 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Ball_Text_0, MSGBOX_SIGN
	return


UbeCity_SilphCo_1F_EventScript_Shelf::
# 39 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Shelf_Text_0, MSGBOX_SIGN
	return


UbeCity_SilphCo_1F_EventScript_Florian::
# 43 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	trainerbattle_single TRAINER_FLORIAN, UbeCity_SilphCo_1F_Text_FlorianIntro, UbeCity_SilphCo_1F_Text_FlorianDefeat
# 44 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_Text_FlorianPost, MSGBOX_AUTOCLOSE
	return


UbeCity_SilphCo_1F_EventScript_Sales_Text_0:
# 6 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Silph Co., Tiksi Sales Office! You're our\n"
	.string "first customer since… well, welcome,\l"
	.string "Outsider! Please look. Please buy\l"
	.string "something.$"

UbeCity_SilphCo_1F_EventScript_Sales_Text_1:
# 9 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Thank you! Tell everyone. Tell anyone.$"

UbeCity_SilphCo_1F_EventScript_Samples_Text_0:
# 27 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "These are only samples, so please don't\n"
	.string "open them. We had thirty once, Outsider.\l"
	.string "The sand gets into the hinges.$"

UbeCity_SilphCo_1F_EventScript_Worker_Text_0:
# 31 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "I carry the boxes in, and then I carry\n"
	.string "them out again. Business, they call it.$"

UbeCity_SilphCo_1F_EventScript_Ball_Text_0:
# 35 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "A sample Poké Ball. It's glued to the\n"
	.string "table.$"

UbeCity_SilphCo_1F_EventScript_Shelf_Text_0:
# 39 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Folders and folders of orders that were\n"
	.string "never placed.$"

UbeCity_SilphCo_1F_Text_FlorianIntro::
# 47 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Are you buying, Outsider? No? Then\n"
	.string "you've time to amuse me.$"

UbeCity_SilphCo_1F_Text_FlorianDefeat::
# 51 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Worth every coin.$"

UbeCity_SilphCo_1F_Text_FlorianPost::
# 55 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "I collect things that nobody else in\n"
	.string "Tiksi has. The manager upstairs sends\l"
	.string "me a list. Lately it's been a very odd\l"
	.string "list.$"
