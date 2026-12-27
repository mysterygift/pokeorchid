Route316_MapScripts::
	.byte 0


Route316_EventScript_Rizwan::
# 4 "data/maps/Route316/scripts.pory"
	trainerbattle_single TRAINER_RIZWAN_ROUTE316, Route316_Text_RizwanIntro, Route316_Text_RizwanDefeat
# 5 "data/maps/Route316/scripts.pory"
	msgbox Route316_EventScript_Rizwan_Text_0, MSGBOX_AUTOCLOSE
	end


Route316_EventScript_UncleBok::
# 18 "data/maps/Route316/scripts.pory"
	trainerbattle_single TRAINER_UNCLE_BOK_ROUTE316, Route316_Text_UncleBokIntro, Route316_Text_UncleBokDefeat
# 19 "data/maps/Route316/scripts.pory"
	msgbox Route316_EventScript_UncleBok_Text_0, MSGBOX_AUTOCLOSE
	end


Route316_EventScript_Jayden::
# 32 "data/maps/Route316/scripts.pory"
	trainerbattle_single TRAINER_JAYDEN_ROUTE316, Route316_Text_JaydenIntro, Route316_Text_JaydenDefeat
# 33 "data/maps/Route316/scripts.pory"
	msgbox Route316_EventScript_Jayden_Text_0, MSGBOX_AUTOCLOSE
	end


Route316_EventScript_Prakash::
# 46 "data/maps/Route316/scripts.pory"
	trainerbattle_single TRAINER_PRAKASH_ROUTE316, Route316_Text_PrakashIntro, Route316_Text_PrakashDefeat
# 47 "data/maps/Route316/scripts.pory"
	msgbox Route316_EventScript_Prakash_Text_0, MSGBOX_AUTOCLOSE
	end


Route316_EventScript_MeiFen::
# 60 "data/maps/Route316/scripts.pory"
	trainerbattle_single TRAINER_MEI_FEN_ROUTE316, Route316_Text_MeiFenIntro, Route316_Text_MeiFenDefeat
# 61 "data/maps/Route316/scripts.pory"
	msgbox Route316_EventScript_MeiFen_Text_0, MSGBOX_AUTOCLOSE
	end


Route316_EventScript_Suhaimi::
# 74 "data/maps/Route316/scripts.pory"
	trainerbattle_single TRAINER_SUHAIMI_ROUTE316, Route316_Text_SuhaimiIntro, Route316_Text_SuhaimiDefeat
# 75 "data/maps/Route316/scripts.pory"
	msgbox Route316_EventScript_Suhaimi_Text_0, MSGBOX_AUTOCLOSE
	end


Route316_EventScript_SenseiKoh::
# 88 "data/maps/Route316/scripts.pory"
	trainerbattle_single TRAINER_SENSEI_KOH_ROUTE316, Route316_Text_SenseiKohIntro, Route316_Text_SenseiKohDefeat
# 89 "data/maps/Route316/scripts.pory"
	msgbox Route316_EventScript_SenseiKoh_Text_0, MSGBOX_AUTOCLOSE
	end


Route316_EventScript_RouteSign::
# 102 "data/maps/Route316/scripts.pory"
	msgbox Route316_EventScript_RouteSign_Text_0, MSGBOX_SIGN
	return


Route316_EventScript_Rizwan_Text_0:
# 5 "data/maps/Route316/scripts.pory"
	.string "Everybody stops here before the climb.\n"
	.string "Nobody wants to be tired by the first\l"
	.string "cave.$"

Route316_EventScript_UncleBok_Text_0:
# 19 "data/maps/Route316/scripts.pory"
	.string "Climbing can wait. The mountain's not\n"
	.string "going anywhere.$"

Route316_EventScript_Jayden_Text_0:
# 33 "data/maps/Route316/scripts.pory"
	.string "OK, it was twelve laps. But they were big\n"
	.string "ones.$"

Route316_EventScript_Prakash_Text_0:
# 47 "data/maps/Route316/scripts.pory"
	.string "Mt. Batok's full of Rock types. Practise\n"
	.string "on mine, and theirs won't surprise you.$"

Route316_EventScript_MeiFen_Text_0:
# 61 "data/maps/Route316/scripts.pory"
	.string "He punches a tree. My Riolu punches a\n"
	.string "tree. I hold the towels.$"

Route316_EventScript_Suhaimi_Text_0:
# 75 "data/maps/Route316/scripts.pory"
	.string "If you get stuck up there, come back\n"
	.string "down here. There's no shame in it.$"

Route316_EventScript_SenseiKoh_Text_0:
# 89 "data/maps/Route316/scripts.pory"
	.string "What's behind me took me ten years to\n"
	.string "learn. Take it. I know it by heart.$"

Route316_EventScript_RouteSign_Text_0:
# 102 "data/maps/Route316/scripts.pory"
	.string "Route 316\n"
	.string "The foot of Mt. Batok. There is no way\l"
	.string "through.$"

Route316_Text_RizwanIntro::
# 9 "data/maps/Route316/scripts.pory"
	.string "Are you here to train for Mt. Batok too?$"

Route316_Text_RizwanDefeat::
# 13 "data/maps/Route316/scripts.pory"
	.string "Back to the warm-ups.$"

Route316_Text_UncleBokIntro::
# 23 "data/maps/Route316/scripts.pory"
	.string "I came to get fit for the mountain. Then\n"
	.string "I found the pond.$"

Route316_Text_UncleBokDefeat::
# 27 "data/maps/Route316/scripts.pory"
	.string "Ah well. Back to fishing.$"

Route316_Text_JaydenIntro::
# 37 "data/maps/Route316/scripts.pory"
	.string "Fifty laps! I've done fifty laps! Fight\n"
	.string "me!$"

Route316_Text_JaydenDefeat::
# 41 "data/maps/Route316/scripts.pory"
	.string "Can't… breathe…$"

Route316_Text_PrakashIntro::
# 51 "data/maps/Route316/scripts.pory"
	.string "Rule one of climbing: know the rock.\n"
	.string "Meet the rock!$"

Route316_Text_PrakashDefeat::
# 55 "data/maps/Route316/scripts.pory"
	.string "The rock has met you.$"

Route316_Text_MeiFenIntro::
# 65 "data/maps/Route316/scripts.pory"
	.string "My Riolu's been copying the Black Belt\n"
	.string "all week.$"

Route316_Text_MeiFenDefeat::
# 69 "data/maps/Route316/scripts.pory"
	.string "It's still learning.$"

Route316_Text_SuhaimiIntro::
# 79 "data/maps/Route316/scripts.pory"
	.string "I turned back at the second cave last\n"
	.string "year. Not this time!$"

Route316_Text_SuhaimiDefeat::
# 83 "data/maps/Route316/scripts.pory"
	.string "Maybe next year.$"

Route316_Text_SenseiKohIntro::
# 93 "data/maps/Route316/scripts.pory"
	.string "You've come to the end of the road. So\n"
	.string "this is your last lesson.$"

Route316_Text_SenseiKohDefeat::
# 97 "data/maps/Route316/scripts.pory"
	.string "The student is ready.$"
