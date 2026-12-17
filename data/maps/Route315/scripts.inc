Route315_MapScripts::
	.byte 0


Route315_EventScript_Sign::
# 5 "data/maps/Route315/scripts.pory"
	msgbox Route315_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


Route315_EventScript_PlantSign::
# 9 "data/maps/Route315/scripts.pory"
	msgbox Route315_EventScript_PlantSign_Text_0, MSGBOX_SIGN
	return


Route315_EventScript_Worker::
# 13 "data/maps/Route315/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_ge Route315_EventScript_Worker_1
# 15 "data/maps/Route315/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq Route315_EventScript_Worker_2
# 17 "data/maps/Route315/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, Route315_EventScript_Worker_3
# 20 "data/maps/Route315/scripts.pory"
	msgbox Route315_EventScript_Worker_Text_3, MSGBOX_NPC
	return

Route315_EventScript_Worker_1:
# 14 "data/maps/Route315/scripts.pory"
	msgbox Route315_EventScript_Worker_Text_0, MSGBOX_NPC
	return

Route315_EventScript_Worker_2:
# 16 "data/maps/Route315/scripts.pory"
	msgbox Route315_EventScript_Worker_Text_1, MSGBOX_NPC
	return

Route315_EventScript_Worker_3:
# 18 "data/maps/Route315/scripts.pory"
	msgbox Route315_EventScript_Worker_Text_2, MSGBOX_NPC
	return


Route315_EventScript_BoonKee::
# 25 "data/maps/Route315/scripts.pory"
	trainerbattle_single TRAINER_BOON_KEE, Route315_Text_BoonKeeIntro, Route315_Text_BoonKeeDefeat
# 26 "data/maps/Route315/scripts.pory"
	msgbox Route315_Text_BoonKeePost, MSGBOX_AUTOCLOSE
	return


Route315_EventScript_Nisha::
# 42 "data/maps/Route315/scripts.pory"
	trainerbattle_single TRAINER_NISHA, Route315_Text_NishaIntro, Route315_Text_NishaDefeat
# 43 "data/maps/Route315/scripts.pory"
	msgbox Route315_Text_NishaPost, MSGBOX_AUTOCLOSE
	return


Route315_EventScript_Darwisy::
# 59 "data/maps/Route315/scripts.pory"
	trainerbattle_single TRAINER_DARWISY, Route315_Text_DarwisyIntro, Route315_Text_DarwisyDefeat
# 60 "data/maps/Route315/scripts.pory"
	msgbox Route315_Text_DarwisyPost, MSGBOX_AUTOCLOSE
	return


Route315_EventScript_Rizwan::
# 76 "data/maps/Route315/scripts.pory"
	trainerbattle_single TRAINER_RIZWAN, Route315_Text_RizwanIntro, Route315_Text_RizwanDefeat
# 77 "data/maps/Route315/scripts.pory"
	msgbox Route315_Text_RizwanPost, MSGBOX_AUTOCLOSE
	return


Route315_EventScript_Annelies::
# 93 "data/maps/Route315/scripts.pory"
	trainerbattle_single TRAINER_ANNELIES, Route315_Text_AnneliesIntro, Route315_Text_AnneliesDefeat
# 94 "data/maps/Route315/scripts.pory"
	msgbox Route315_Text_AnneliesPost, MSGBOX_AUTOCLOSE
	return


Route315_EventScript_Jeroen::
# 110 "data/maps/Route315/scripts.pory"
	trainerbattle_single TRAINER_JEROEN, Route315_Text_JeroenIntro, Route315_Text_JeroenDefeat
# 111 "data/maps/Route315/scripts.pory"
	msgbox Route315_Text_JeroenPost, MSGBOX_AUTOCLOSE
	return


Route315_EventScript_Selvam::
# 127 "data/maps/Route315/scripts.pory"
	trainerbattle_single TRAINER_SELVAM, Route315_Text_SelvamIntro, Route315_Text_SelvamDefeat
# 128 "data/maps/Route315/scripts.pory"
	msgbox Route315_Text_SelvamPost, MSGBOX_AUTOCLOSE
	return


Route315_EventScript_ZiYang::
# 144 "data/maps/Route315/scripts.pory"
	trainerbattle_single TRAINER_ZI_YANG, Route315_Text_ZiYangIntro, Route315_Text_ZiYangDefeat
# 145 "data/maps/Route315/scripts.pory"
	msgbox Route315_Text_ZiYangPost, MSGBOX_AUTOCLOSE
	return


Route315_EventScript_Grunt1::
# 161 "data/maps/Route315/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_ROUTE_315_1, Route315_Text_Grunt1Intro, Route315_Text_Grunt1Defeat
# 162 "data/maps/Route315/scripts.pory"
	msgbox Route315_Text_Grunt1Post, MSGBOX_AUTOCLOSE
	return


Route315_EventScript_Grunt2::
# 178 "data/maps/Route315/scripts.pory"
	trainerbattle_single TRAINER_GRUNT_ROUTE_315_2, Route315_Text_Grunt2Intro, Route315_Text_Grunt2Defeat
# 179 "data/maps/Route315/scripts.pory"
	msgbox Route315_Text_Grunt2Post, MSGBOX_AUTOCLOSE
	return


Route315_EventScript_Sign_Text_0:
# 5 "data/maps/Route315/scripts.pory"
	.string "Route 315\n"
	.string "West: Inka City\p"
	.string "East: Tosa Desalination Plant$"

Route315_EventScript_PlantSign_Text_0:
# 9 "data/maps/Route315/scripts.pory"
	.string "Tosa Desalination Plant\n"
	.string "North, at the end of the road$"

Route315_EventScript_Worker_Text_0:
# 14 "data/maps/Route315/scripts.pory"
	.string "I've got my pass back! They took a new\n"
	.string "photo. I look much happier in this one.$"

Route315_EventScript_Worker_Text_1:
# 16 "data/maps/Route315/scripts.pory"
	.string "They're building it again, and they've\n"
	.string "kept my job for me. I come and look\l"
	.string "every day.$"

Route315_EventScript_Worker_Text_2:
# 18 "data/maps/Route315/scripts.pory"
	.string "Nineteen years I worked there. Every\n"
	.string "one of us got out. I keep telling myself\l"
	.string "that.$"

Route315_EventScript_Worker_Text_3:
# 20 "data/maps/Route315/scripts.pory"
	.string "I've got a shift to start, and two\n"
	.string "people in blue bandanas say I can't.\p"
	.string "They had my pass off me. My mates on\n"
	.string "the night shift never came home.$"

Route315_Text_BoonKeeIntro::
# 29 "data/maps/Route315/scripts.pory"
	.string "Nothing's biting today. The sea's gone\n"
	.string "warm by the pipes.$"

Route315_Text_BoonKeeDefeat::
# 33 "data/maps/Route315/scripts.pory"
	.string "You, on the other hand, do bite.$"

Route315_Text_BoonKeePost::
# 37 "data/maps/Route315/scripts.pory"
	.string "The plant's pipes run all the way out\n"
	.string "there. Usually you can hear the pumps.\l"
	.string "Not today.$"

Route315_Text_NishaIntro::
# 46 "data/maps/Route315/scripts.pory"
	.string "I'm guarding the sandcastle! Nobody\n"
	.string "gets past!$"

Route315_Text_NishaDefeat::
# 50 "data/maps/Route315/scripts.pory"
	.string "The sandcastle fell down!$"

Route315_Text_NishaPost::
# 54 "data/maps/Route315/scripts.pory"
	.string "That's fine. I'll build a bigger one, with\n"
	.string "a moat.$"

Route315_Text_DarwisyIntro::
# 63 "data/maps/Route315/scripts.pory"
	.string "I'm attacking the sandcastle! You can\n"
	.string "be on my side if you beat me!$"

Route315_Text_DarwisyDefeat::
# 67 "data/maps/Route315/scripts.pory"
	.string "You're too strong to be on my side!$"

Route315_Text_DarwisyPost::
# 71 "data/maps/Route315/scripts.pory"
	.string "She always wins. She has the bucket.$"

Route315_Text_RizwanIntro::
# 80 "data/maps/Route315/scripts.pory"
	.string "Out here, nobody asks you to fix the\n"
	.string "printer!$"

Route315_Text_RizwanDefeat::
# 84 "data/maps/Route315/scripts.pory"
	.string "That's me sunk.$"

Route315_Text_RizwanPost::
# 88 "data/maps/Route315/scripts.pory"
	.string "I work in Inka, in the warehouses. Every\n"
	.string "lunchtime I swim out here and say\l"
	.string "nothing to anybody.$"

Route315_Text_AnneliesIntro::
# 97 "data/maps/Route315/scripts.pory"
	.string "Mind the pipes. The water tastes odd\n"
	.string "round there!$"

Route315_Text_AnneliesDefeat::
# 101 "data/maps/Route315/scripts.pory"
	.string "I've swallowed half the sea.$"

Route315_Text_AnneliesPost::
# 105 "data/maps/Route315/scripts.pory"
	.string "The plant takes in sea water and sends\n"
	.string "drinking water back. Half of Tosa is on\l"
	.string "it. Try doing without for a day.$"

Route315_Text_JeroenIntro::
# 114 "data/maps/Route315/scripts.pory"
	.string "Off watch, on the beach, and still\n"
	.string "looking at the sea. Battle me, quick!$"

Route315_Text_JeroenDefeat::
# 118 "data/maps/Route315/scripts.pory"
	.string "That beat watching waves.$"

Route315_Text_JeroenPost::
# 122 "data/maps/Route315/scripts.pory"
	.string "No ship's docked at the plant for two\n"
	.string "days. They're usually in and out like the\l"
	.string "tide.$"

Route315_Text_SelvamIntro::
# 131 "data/maps/Route315/scripts.pory"
	.string "You found my clearing! That means a\n"
	.string "battle. My rule.$"

Route315_Text_SelvamDefeat::
# 135 "data/maps/Route315/scripts.pory"
	.string "And now it's your clearing.$"

Route315_Text_SelvamPost::
# 139 "data/maps/Route315/scripts.pory"
	.string "I camp here for the quiet. Last night\n"
	.string "there were trucks on the plant's road,\l"
	.string "with no lights on.$"

Route315_Text_ZiYangIntro::
# 148 "data/maps/Route315/scripts.pory"
	.string "I've been told not to go up that road.\n"
	.string "So I'm telling you!$"

Route315_Text_ZiYangDefeat::
# 152 "data/maps/Route315/scripts.pory"
	.string "All right. Go up it, then.$"

Route315_Text_ZiYangPost::
# 156 "data/maps/Route315/scripts.pory"
	.string "Two people in blue bandanas sent me\n"
	.string "back down here. They weren't nice about\l"
	.string "it.$"

Route315_Text_Grunt1Intro::
# 165 "data/maps/Route315/scripts.pory"
	.string "Road's shut. Didn't you see the\n"
	.string "barriers?$"

Route315_Text_Grunt1Defeat::
# 169 "data/maps/Route315/scripts.pory"
	.string "Then who's minding the barriers?!$"

Route315_Text_Grunt1Post::
# 173 "data/maps/Route315/scripts.pory"
	.string "Nobody was meant to get this far. That\n"
	.string "was the whole point of digging up the\l"
	.string "street!$"

Route315_Text_Grunt2Intro::
# 182 "data/maps/Route315/scripts.pory"
	.string "Plant's closed for maintenance. We're\n"
	.string "the maintenance.$"

Route315_Text_Grunt2Defeat::
# 186 "data/maps/Route315/scripts.pory"
	.string "We're not very good at maintenance.$"

Route315_Text_Grunt2Post::
# 190 "data/maps/Route315/scripts.pory"
	.string "Go on up, then. You'll see a lot of people\n"
	.string "who know what they're doing. I'm not one\l"
	.string "of them.$"
