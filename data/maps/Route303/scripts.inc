Route303_MapScripts::
# 2 "data/maps/Route303/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, Route303_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

Route303_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/Route303/scripts.pory"
	setflag FLAG_FABER_RELAID_SEEN
# 5 "data/maps/Route303/scripts.pory"
	getplayerxy VAR_TEMP_0, VAR_TEMP_1
# 6 "data/maps/Route303/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, Route303_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 6 "data/maps/Route303/scripts.pory"
	compare VAR_TEMP_1, 6
	goto_if_le Route303_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

Route303_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 7 "data/maps/Route303/scripts.pory"
	setflag FLAG_TEMP_ROUTE303_HIDE_SAGES
	return


Route303_EventScript_Goh::
# 13 "data/maps/Route303/scripts.pory"
	trainerbattle_single TRAINER_GOH_ROUTE303, Route303_Text_GohIntro, Route303_Text_GohDefeat
# 14 "data/maps/Route303/scripts.pory"
	msgbox Route303_EventScript_Goh_Text_0, MSGBOX_AUTOCLOSE
	end


Route303_EventScript_Hakim::
# 27 "data/maps/Route303/scripts.pory"
	trainerbattle_single TRAINER_HAKIM_ROUTE303, Route303_Text_HakimIntro, Route303_Text_HakimDefeat
# 28 "data/maps/Route303/scripts.pory"
	msgbox Route303_EventScript_Hakim_Text_0, MSGBOX_AUTOCLOSE
	end


Route303_EventScript_Danish::
# 41 "data/maps/Route303/scripts.pory"
	trainerbattle_single TRAINER_DANISH_ROUTE303, Route303_Text_DanishIntro, Route303_Text_DanishDefeat
# 42 "data/maps/Route303/scripts.pory"
	msgbox Route303_EventScript_Danish_Text_0, MSGBOX_AUTOCLOSE
	end


Route303_EventScript_KaiJie::
# 55 "data/maps/Route303/scripts.pory"
	trainerbattle_single TRAINER_KAI_JIE_ROUTE303, Route303_Text_KaiJieIntro, Route303_Text_KaiJieDefeat
# 56 "data/maps/Route303/scripts.pory"
	msgbox Route303_EventScript_KaiJie_Text_0, MSGBOX_AUTOCLOSE
	end


Route303_EventScript_NurAini::
# 69 "data/maps/Route303/scripts.pory"
	trainerbattle_single TRAINER_NUR_AINI_ROUTE303, Route303_Text_NurAiniIntro, Route303_Text_NurAiniDefeat
# 70 "data/maps/Route303/scripts.pory"
	msgbox Route303_EventScript_NurAini_Text_0, MSGBOX_AUTOCLOSE
	end


Route303_EventScript_OldPilgrim::
# 83 "data/maps/Route303/scripts.pory"
	msgbox Route303_EventScript_OldPilgrim_Text_0, MSGBOX_NPC
	return


Route303_EventScript_Sage1::
# 87 "data/maps/Route303/scripts.pory"
	msgbox Route303_EventScript_Sage1_Text_0, MSGBOX_NPC
	return


Route303_EventScript_Sage2::
# 91 "data/maps/Route303/scripts.pory"
	msgbox Route303_EventScript_Sage2_Text_0, MSGBOX_NPC
	return


Route303_EventScript_Sage3::
# 95 "data/maps/Route303/scripts.pory"
	msgbox Route303_EventScript_Sage3_Text_0, MSGBOX_NPC
	return


Route303_EventScript_Sage4::
# 99 "data/maps/Route303/scripts.pory"
	msgbox Route303_EventScript_Sage4_Text_0, MSGBOX_NPC
	return


Route303_EventScript_Sage5::
# 103 "data/maps/Route303/scripts.pory"
	msgbox Route303_EventScript_Sage5_Text_0, MSGBOX_NPC
	return


Route303_EventScript_RouteSign::
# 107 "data/maps/Route303/scripts.pory"
	msgbox Route303_EventScript_RouteSign_Text_0, MSGBOX_SIGN
	return


Route303_EventScript_Goh_Text_0:
# 14 "data/maps/Route303/scripts.pory"
	.string "Going down's the easy part. It's coming\n"
	.string "home to Faber Town that gets my knees.$"

Route303_EventScript_Hakim_Text_0:
# 28 "data/maps/Route303/scripts.pory"
	.string "There's a set of steps down to the\n"
	.string "woods from here. Not everybody spots\l"
	.string "them.$"

Route303_EventScript_Danish_Text_0:
# 42 "data/maps/Route303/scripts.pory"
	.string "The road's just over that ledge. You'd\n"
	.string "never know, would you?$"

Route303_EventScript_KaiJie_Text_0:
# 56 "data/maps/Route303/scripts.pory"
	.string "I've stood here since breakfast, and a\n"
	.string "Hoppip landed on my head. Best day ever.$"

Route303_EventScript_NurAini_Text_0:
# 70 "data/maps/Route303/scripts.pory"
	.string "Those sages haven't moved since I sat\n"
	.string "down. I admire it, really.$"

Route303_EventScript_OldPilgrim_Text_0:
# 83 "data/maps/Route303/scripts.pory"
	.string "I used to queue. Now I stand by the\n"
	.string "bench and let the shrine come to me.$"

Route303_EventScript_Sage1_Text_0:
# 87 "data/maps/Route303/scripts.pory"
	.string "Sage: The gate is just there. We are\n"
	.string "nearly in.\p"
	.string "Sage: We have been nearly in for some\n"
	.string "time.$"

Route303_EventScript_Sage2_Text_0:
# 91 "data/maps/Route303/scripts.pory"
	.string "Sage: We have come on a pilgrimage to\n"
	.string "Kantu Shrine. Patience is a virtue.$"

Route303_EventScript_Sage3_Text_0:
# 95 "data/maps/Route303/scripts.pory"
	.string "Sage: A young Trainer once asked me how\n"
	.string "long the queue takes.\p"
	.string "Sage: They came back with four Badges,\n"
	.string "and we had all gone in.$"

Route303_EventScript_Sage4_Text_0:
# 99 "data/maps/Route303/scripts.pory"
	.string "Sage: The one in front of me is humming.\n"
	.string "Patience is a virtue.$"

Route303_EventScript_Sage5_Text_0:
# 103 "data/maps/Route303/scripts.pory"
	.string "Sage: Is this the end of the queue?\n"
	.string "Good. I should like to be at the end of\l"
	.string "something.$"

Route303_EventScript_RouteSign_Text_0:
# 107 "data/maps/Route303/scripts.pory"
	.string "Route 303\n"
	.string "North: Kantu Falls\l"
	.string "South: Faber Town$"

Route303_Text_GohIntro::
# 18 "data/maps/Route303/scripts.pory"
	.string "Mind the steps! It's a long way down to\n"
	.string "the falls.$"

Route303_Text_GohDefeat::
# 22 "data/maps/Route303/scripts.pory"
	.string "I've gone and slipped.$"

Route303_Text_HakimIntro::
# 32 "data/maps/Route303/scripts.pory"
	.string "I train up here so nobody sees me fall\n"
	.string "over.$"

Route303_Text_HakimDefeat::
# 36 "data/maps/Route303/scripts.pory"
	.string "And now somebody has.$"

Route303_Text_DanishIntro::
# 46 "data/maps/Route303/scripts.pory"
	.string "This is my glade! Well, I got here first.$"

Route303_Text_DanishDefeat::
# 50 "data/maps/Route303/scripts.pory"
	.string "All right, you can share it.$"

Route303_Text_KaiJieIntro::
# 60 "data/maps/Route303/scripts.pory"
	.string "Shh. I'm being a tree. …You saw me, didn't\n"
	.string "you?$"

Route303_Text_KaiJieDefeat::
# 64 "data/maps/Route303/scripts.pory"
	.string "I need better leaves.$"

Route303_Text_NurAiniIntro::
# 74 "data/maps/Route303/scripts.pory"
	.string "Everybody up at the gate's queueing. I\n"
	.string "brought lunch instead.$"

Route303_Text_NurAiniDefeat::
# 78 "data/maps/Route303/scripts.pory"
	.string "You can have a sandwich.$"
