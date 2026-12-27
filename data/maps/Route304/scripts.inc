Route304_MapScripts::
	.byte 0


Route304_EventScript_PlaceholderSign::
# 4 "data/maps/Route304/scripts.pory"
	msgbox Route304_EventScript_PlaceholderSign_Text_0, MSGBOX_SIGN
	return


Route304_EventScript_Route1::
# 10 "data/maps/Route304/scripts.pory"
	msgbox Route304_EventScript_Route1_Text_0, MSGBOX_NPC
	return


Route304_EventScript_Faizal::
# 15 "data/maps/Route304/scripts.pory"
	trainerbattle_single TRAINER_FAIZAL_ROUTE304, Route304_Text_FaizalIntro, Route304_Text_FaizalDefeat
# 16 "data/maps/Route304/scripts.pory"
	msgbox Route304_EventScript_Faizal_Text_0, MSGBOX_AUTOCLOSE
	end


Route304_EventScript_Ryan::
# 29 "data/maps/Route304/scripts.pory"
	trainerbattle_single TRAINER_RYAN_ROUTE304, Route304_Text_RyanIntro, Route304_Text_RyanDefeat
# 30 "data/maps/Route304/scripts.pory"
	msgbox Route304_EventScript_Ryan_Text_0, MSGBOX_AUTOCLOSE
	end


Route304_EventScript_Bala::
# 43 "data/maps/Route304/scripts.pory"
	trainerbattle_single TRAINER_BALA_ROUTE304, Route304_Text_BalaIntro, Route304_Text_BalaDefeat
# 44 "data/maps/Route304/scripts.pory"
	msgbox Route304_EventScript_Bala_Text_0, MSGBOX_AUTOCLOSE
	end


Route304_EventScript_Ashwin::
# 57 "data/maps/Route304/scripts.pory"
	trainerbattle_single TRAINER_ASHWIN_ROUTE304, Route304_Text_AshwinIntro, Route304_Text_AshwinDefeat
# 58 "data/maps/Route304/scripts.pory"
	msgbox Route304_EventScript_Ashwin_Text_0, MSGBOX_AUTOCLOSE
	end


Route304_EventScript_XinYi::
# 71 "data/maps/Route304/scripts.pory"
	trainerbattle_single TRAINER_XIN_YI_ROUTE304, Route304_Text_XinYiIntro, Route304_Text_XinYiDefeat
# 72 "data/maps/Route304/scripts.pory"
	msgbox Route304_EventScript_XinYi_Text_0, MSGBOX_AUTOCLOSE
	end


Route304_EventScript_MrLim::
# 85 "data/maps/Route304/scripts.pory"
	trainerbattle_single TRAINER_MR_LIM_ROUTE304, Route304_Text_MrLimIntro, Route304_Text_MrLimDefeat
# 86 "data/maps/Route304/scripts.pory"
	msgbox Route304_EventScript_MrLim_Text_0, MSGBOX_AUTOCLOSE
	end


Route304_EventScript_PlaceholderSign_Text_0:
# 4 "data/maps/Route304/scripts.pory"
	.string "Route 304\n"
	.string "West: Kantu Falls\l"
	.string "East: Galangal Forest$"

Route304_EventScript_Route1_Text_0:
# 10 "data/maps/Route304/scripts.pory"
	.string "I packed kaya toast for the walk. Want\n"
	.string "to share? …Oh, I already ate it.$"

Route304_EventScript_Faizal_Text_0:
# 16 "data/maps/Route304/scripts.pory"
	.string "Just hop off the ledge to get down.\n"
	.string "Everybody does.$"

Route304_EventScript_Ryan_Text_0:
# 30 "data/maps/Route304/scripts.pory"
	.string "This way comes out right by the forest.\n"
	.string "You haven't missed anything.$"

Route304_EventScript_Bala_Text_0:
# 44 "data/maps/Route304/scripts.pory"
	.string "Which way's Mt. Batok? …That way? But\n"
	.string "I've just come from there!$"

Route304_EventScript_Ashwin_Text_0:
# 58 "data/maps/Route304/scripts.pory"
	.string "The road stops here. After this you've\n"
	.string "got to follow the worn bits of grass.$"

Route304_EventScript_XinYi_Text_0:
# 72 "data/maps/Route304/scripts.pory"
	.string "Follow the trees round, and look for\n"
	.string "where it goes dark. That's the forest.$"

Route304_EventScript_MrLim_Text_0:
# 86 "data/maps/Route304/scripts.pory"
	.string "Tropius grows the fruit and I bring the\n"
	.string "plates. It's a good arrangement.$"

Route304_Text_FaizalIntro::
# 20 "data/maps/Route304/scripts.pory"
	.string "I climbed all the way up here for the\n"
	.string "tall grass. It's worth it!$"

Route304_Text_FaizalDefeat::
# 24 "data/maps/Route304/scripts.pory"
	.string "My Bugs want to go home.$"

Route304_Text_RyanIntro::
# 34 "data/maps/Route304/scripts.pory"
	.string "Nobody comes this way! Are you lost, or\n"
	.string "are you brave?$"

Route304_Text_RyanDefeat::
# 38 "data/maps/Route304/scripts.pory"
	.string "Brave, then.$"

Route304_Text_BalaIntro::
# 48 "data/maps/Route304/scripts.pory"
	.string "I came for the mountains, and I've been\n"
	.string "stuck in these trees for an hour!$"

Route304_Text_BalaDefeat::
# 52 "data/maps/Route304/scripts.pory"
	.string "Now I'm lost AND beaten.$"

Route304_Text_AshwinIntro::
# 62 "data/maps/Route304/scripts.pory"
	.string "Last one to the forest's a rotten\n"
	.string "Exeggcute!$"

Route304_Text_AshwinDefeat::
# 66 "data/maps/Route304/scripts.pory"
	.string "You're fast AND strong. That's not fair.$"

Route304_Text_XinYiIntro::
# 76 "data/maps/Route304/scripts.pory"
	.string "It's so quiet in here. Shall we make some\n"
	.string "noise?$"

Route304_Text_XinYiDefeat::
# 80 "data/maps/Route304/scripts.pory"
	.string "That was loud enough for me.$"

Route304_Text_MrLimIntro::
# 90 "data/maps/Route304/scripts.pory"
	.string "My Tropius and I come here for a picnic\n"
	.string "every weekend. Care to join us?$"

Route304_Text_MrLimDefeat::
# 94 "data/maps/Route304/scripts.pory"
	.string "Well, that's lunch over.$"
