DesalinationPlant_FilterHall_MapScripts::
	.byte 0


DesalinationPlant_FilterHall_EventScript_Worker1::
# 4 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	msgbox DesalinationPlant_FilterHall_EventScript_Worker1_Text_0, MSGBOX_NPC
	return


DesalinationPlant_FilterHall_EventScript_Worker2::
# 8 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	msgbox DesalinationPlant_FilterHall_EventScript_Worker2_Text_0, MSGBOX_NPC
	return


DesalinationPlant_FilterHall_EventScript_Scientist::
# 12 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	msgbox DesalinationPlant_FilterHall_EventScript_Scientist_Text_0, MSGBOX_NPC
	return


DesalinationPlant_FilterHall_EventScript_Console::
# 16 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	msgbox DesalinationPlant_FilterHall_EventScript_Console_Text_0, MSGBOX_SIGN
	return


DesalinationPlant_FilterHall_EventScript_Grunt1::
# 20 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_DESALINATION_4, DesalinationPlant_FilterHall_EventScript_Grunt1_Text_0, DesalinationPlant_FilterHall_EventScript_Grunt1_Text_1
# 21 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	msgbox DesalinationPlant_FilterHall_EventScript_Grunt1_Text_2, MSGBOX_AUTOCLOSE
	return


DesalinationPlant_FilterHall_EventScript_Grunt2::
# 25 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_DESALINATION_5, DesalinationPlant_FilterHall_EventScript_Grunt2_Text_0, DesalinationPlant_FilterHall_EventScript_Grunt2_Text_1
# 26 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	msgbox DesalinationPlant_FilterHall_EventScript_Grunt2_Text_2, MSGBOX_AUTOCLOSE
	return


DesalinationPlant_FilterHall_EventScript_Grunt3::
# 30 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_DESALINATION_6, DesalinationPlant_FilterHall_EventScript_Grunt3_Text_0, DesalinationPlant_FilterHall_EventScript_Grunt3_Text_1
# 31 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	msgbox DesalinationPlant_FilterHall_EventScript_Grunt3_Text_2, MSGBOX_AUTOCLOSE
	return


DesalinationPlant_FilterHall_EventScript_Worker1_Text_0:
# 4 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	.string "The sea comes in at this end. It goes\n"
	.string "through the filters, comes out fit to\l"
	.string "drink, and goes on to the boiler.$"

DesalinationPlant_FilterHall_EventScript_Worker2_Text_0:
# 8 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	.string "They told us to sit down and be quiet.\n"
	.string "So we're standing up and being quiet.\l"
	.string "It's the best I could do.$"

DesalinationPlant_FilterHall_EventScript_Scientist_Text_0:
# 12 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	.string "Never let sea water near a boiler! The\n"
	.string "salt wrecks it.\p"
	.string "There's a trap on the pipe, through\n"
	.string "there. If any gets that far, it snaps\l"
	.string "shut. So it has to go through the\l"
	.string "filters first.$"

DesalinationPlant_FilterHall_EventScript_Console_Text_0:
# 16 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	.string "SEA IN: PLENTY.\n"
	.string "FILTERS: READY.\p"
	.string "TO BOILER 1: NOTHING.\n"
	.string "OUT TO SEA: PLENTY.$"

DesalinationPlant_FilterHall_EventScript_Grunt1_Text_0:
# 20 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	.string "You can't come in here! You're not\n"
	.string "wearing a hard hat!$"

DesalinationPlant_FilterHall_EventScript_Grunt1_Text_1:
# 20 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	.string "I'm not wearing one either…$"

DesalinationPlant_FilterHall_EventScript_Grunt1_Text_2:
# 21 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	.string "Nobody gave us hats. Now I think about\n"
	.string "it, nobody told us why we'd need them.$"

DesalinationPlant_FilterHall_EventScript_Grunt2_Text_0:
# 25 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	.string "It's only water. Why does everybody get\n"
	.string "so excited about water?$"

DesalinationPlant_FilterHall_EventScript_Grunt2_Text_1:
# 25 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	.string "All right. I'm a bit excited now.$"

DesalinationPlant_FilterHall_EventScript_Grunt2_Text_2:
# 26 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	.string "My gran queued for water, back when\n"
	.string "Tosa had to ship it all in. She still fills\l"
	.string "every pan in the house.$"

DesalinationPlant_FilterHall_EventScript_Grunt3_Text_0:
# 30 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	.string "Through there? That's valves. You won't\n"
	.string "like it. There are LOTS of valves.$"

DesalinationPlant_FilterHall_EventScript_Grunt3_Text_1:
# 30 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	.string "I hope you like valves, then.$"

DesalinationPlant_FilterHall_EventScript_Grunt3_Text_2:
# 31 "data/maps/DesalinationPlant_FilterHall/scripts.pory"
	.string "We turned every one of them. It took us\n"
	.string "an hour. We had to draw a picture.$"
