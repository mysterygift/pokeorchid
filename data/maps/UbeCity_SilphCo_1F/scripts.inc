UbeCity_SilphCo_1F_MapScripts::
	.byte 0


UbeCity_SilphCo_1F_EventScript_Sales::
# 5 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	lock
# 6 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, UbeCity_SilphCo_1F_EventScript_Sales_2
# 14 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	message UbeCity_SilphCo_1F_EventScript_Sales_Text_2
# 15 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	waitmessage
# 16 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	pokemart UbeCity_SilphCo_1F_Mart
# 17 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Sales_Text_3
# 18 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	release
	return

UbeCity_SilphCo_1F_EventScript_Sales_2:
# 7 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	message UbeCity_SilphCo_1F_EventScript_Sales_Text_0
# 8 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	waitmessage
# 9 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	pokemart UbeCity_SilphCo_1F_MartAfter
# 10 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Sales_Text_1
# 11 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	release
	end


	.align 2
# 21 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
UbeCity_SilphCo_1F_MartAfter:
# 22 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_QUICK_BALL
# 23 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_DUSK_BALL
# 24 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_TIMER_BALL
# 25 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_REPEAT_BALL
# 26 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_METAL_COAT
# 27 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_PROTECTOR
# 28 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_ELECTIRIZER
# 29 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_MAGMARIZER
# 30 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_DUBIOUS_DISC
# 31 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_REAPER_CLOTH
# 32 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_UPGRADE
# 33 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_LINKING_CORD
# 34 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_LUXURY_BALL
# 35 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_EVIOLITE
# 36 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_SAFETY_GOGGLES
# 37 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_HEAVY_DUTY_BOOTS
# 38 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_EJECT_BUTTON
# 39 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_ASSAULT_VEST
# 40 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_FOCUS_SASH
# 41 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_ABILITY_CAPSULE
	.2byte ITEM_NONE

	.align 2
# 44 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
UbeCity_SilphCo_1F_Mart:
# 45 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_QUICK_BALL
# 46 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_DUSK_BALL
# 47 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_TIMER_BALL
# 48 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_REPEAT_BALL
# 49 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_METAL_COAT
# 50 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_PROTECTOR
# 51 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_ELECTIRIZER
# 52 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_MAGMARIZER
# 53 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_DUBIOUS_DISC
# 54 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.2byte ITEM_REAPER_CLOTH
	.2byte ITEM_NONE

UbeCity_SilphCo_1F_EventScript_Samples::
# 58 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	lock
# 59 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	faceplayer
# 60 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, UbeCity_SilphCo_1F_EventScript_Samples_2
# 63 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Samples_Text_1
UbeCity_SilphCo_1F_EventScript_Samples_1:
# 65 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	release
	return

UbeCity_SilphCo_1F_EventScript_Samples_2:
# 61 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Samples_Text_0
	goto UbeCity_SilphCo_1F_EventScript_Samples_1


UbeCity_SilphCo_1F_EventScript_Worker::
# 69 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Worker_Text_0, MSGBOX_NPC
	return


UbeCity_SilphCo_1F_EventScript_Ball::
# 73 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Ball_Text_0, MSGBOX_SIGN
	return


UbeCity_SilphCo_1F_EventScript_Shelf::
# 77 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_EventScript_Shelf_Text_0, MSGBOX_SIGN
	return


UbeCity_SilphCo_1F_EventScript_Florian::
# 81 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	trainerbattle_single TRAINER_FLORIAN, UbeCity_SilphCo_1F_Text_FlorianIntro, UbeCity_SilphCo_1F_Text_FlorianDefeat
# 82 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	msgbox UbeCity_SilphCo_1F_Text_FlorianPost, MSGBOX_AUTOCLOSE
	return


UbeCity_SilphCo_1F_EventScript_Sales_Text_0:
# 7 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Silph Co., Tiksi Sales Office, under new\n"
	.string "management! Everything on the list now\l"
	.string "exists, Outsider. Head office sent us\l"
	.string "the good catalogue.$"

UbeCity_SilphCo_1F_EventScript_Sales_Text_1:
# 10 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Thank you! Did you see? I had to ring\n"
	.string "the till twice today.$"

UbeCity_SilphCo_1F_EventScript_Sales_Text_2:
# 14 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Silph Co., Tiksi Sales Office! You're our\n"
	.string "first customer since… well, welcome,\l"
	.string "Outsider! Please look. Please buy\l"
	.string "something.$"

UbeCity_SilphCo_1F_EventScript_Sales_Text_3:
# 17 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Thank you! Tell everyone. Tell anyone.$"

UbeCity_SilphCo_1F_EventScript_Samples_Text_0:
# 61 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "The fossil machine? Gone, Outsider.\n"
	.string "Shipped off to some Lab on an island\l"
	.string "past Sevii that nobody had heard of.\p"
	.string "If you've got old stones in your Bag,\n"
	.string "that's where they'll wake. Not here.$"

UbeCity_SilphCo_1F_EventScript_Samples_Text_1:
# 63 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "These are only samples, so please don't\n"
	.string "open them. We had thirty once, Outsider.\l"
	.string "The sand gets into the hinges.$"

UbeCity_SilphCo_1F_EventScript_Worker_Text_0:
# 69 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "I carry the boxes in, and then I carry\n"
	.string "them out again. Business, they call it.$"

UbeCity_SilphCo_1F_EventScript_Ball_Text_0:
# 73 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "A sample Poké Ball. It's glued to the\n"
	.string "table.$"

UbeCity_SilphCo_1F_EventScript_Shelf_Text_0:
# 77 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Folders and folders of orders that were\n"
	.string "never placed.$"

UbeCity_SilphCo_1F_Text_FlorianIntro::
# 85 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Are you buying, Outsider? No? Then\n"
	.string "you've time to amuse me.$"

UbeCity_SilphCo_1F_Text_FlorianDefeat::
# 89 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "Worth every coin.$"

UbeCity_SilphCo_1F_Text_FlorianPost::
# 93 "data/maps/UbeCity_SilphCo_1F/scripts.pory"
	.string "I collect things that nobody else in\n"
	.string "Tiksi has. The manager upstairs sends\l"
	.string "me a list. Lately it's been a very odd\l"
	.string "list.$"
