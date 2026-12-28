Route310_MapScripts::
# 2 "data/maps/Route310/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, Route310_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

Route310_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/Route310/scripts.pory"
	call Route310_EventScript_GatePlace
	return


Route310_EventScript_Route1::
# 10 "data/maps/Route310/scripts.pory"
	msgbox Route310_EventScript_Route1_Text_0, MSGBOX_NPC
	return


Route310_EventScript_SiewLan::
# 15 "data/maps/Route310/scripts.pory"
	trainerbattle_single TRAINER_SIEW_LAN_ROUTE310, Route310_Text_SiewLanIntro, Route310_Text_SiewLanDefeat
# 16 "data/maps/Route310/scripts.pory"
	msgbox Route310_EventScript_SiewLan_Text_0, MSGBOX_AUTOCLOSE
	end


Route310_EventScript_Hassan::
# 29 "data/maps/Route310/scripts.pory"
	trainerbattle_single TRAINER_HASSAN_ROUTE310, Route310_Text_HassanIntro, Route310_Text_HassanDefeat
# 30 "data/maps/Route310/scripts.pory"
	msgbox Route310_EventScript_Hassan_Text_0, MSGBOX_AUTOCLOSE
	end


Route310_EventScript_WeiMing::
# 43 "data/maps/Route310/scripts.pory"
	trainerbattle_single TRAINER_WEI_MING_ROUTE310, Route310_Text_WeiMingIntro, Route310_Text_WeiMingDefeat
# 44 "data/maps/Route310/scripts.pory"
	msgbox Route310_EventScript_WeiMing_Text_0, MSGBOX_AUTOCLOSE
	end


Route310_EventScript_UncleBala::
# 57 "data/maps/Route310/scripts.pory"
	trainerbattle_single TRAINER_UNCLE_BALA_ROUTE310, Route310_Text_UncleBalaIntro, Route310_Text_UncleBalaDefeat
# 58 "data/maps/Route310/scripts.pory"
	msgbox Route310_EventScript_UncleBala_Text_0, MSGBOX_AUTOCLOSE
	end


Route310_EventScript_Junaid::
# 71 "data/maps/Route310/scripts.pory"
	trainerbattle_single TRAINER_JUNAID_ROUTE310, Route310_Text_JunaidIntro, Route310_Text_JunaidDefeat
# 72 "data/maps/Route310/scripts.pory"
	msgbox Route310_EventScript_Junaid_Text_0, MSGBOX_AUTOCLOSE
	end


Route310_EventScript_MeiFong::
# 85 "data/maps/Route310/scripts.pory"
	trainerbattle_single TRAINER_MEI_FONG_ROUTE310, Route310_Text_MeiFongIntro, Route310_Text_MeiFongDefeat
# 86 "data/maps/Route310/scripts.pory"
	msgbox Route310_EventScript_MeiFong_Text_0, MSGBOX_AUTOCLOSE
	end


Route310_EventScript_Vincent::
# 99 "data/maps/Route310/scripts.pory"
	trainerbattle_single TRAINER_VINCENT_ROUTE310, Route310_Text_VincentIntro, Route310_Text_VincentDefeat
# 100 "data/maps/Route310/scripts.pory"
	msgbox Route310_EventScript_Vincent_Text_0, MSGBOX_AUTOCLOSE
	end


Route310_EventScript_Grace::
# 113 "data/maps/Route310/scripts.pory"
	trainerbattle_single TRAINER_GRACE_ROUTE310, Route310_Text_GraceIntro, Route310_Text_GraceDefeat
# 114 "data/maps/Route310/scripts.pory"
	msgbox Route310_EventScript_Grace_Text_0, MSGBOX_AUTOCLOSE
	end


Route310_EventScript_Bench::
# 127 "data/maps/Route310/scripts.pory"
	msgbox Route310_EventScript_Bench_Text_0, MSGBOX_NPC
	return


Route310_EventScript_RouteSign::
# 131 "data/maps/Route310/scripts.pory"
	msgbox Route310_EventScript_RouteSign_Text_0, MSGBOX_SIGN
	return


Route310_EventScript_GatePlace::
# 137 "data/maps/Route310/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, Route310_EventScript_GatePlace_2
# 137 "data/maps/Route310/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, Route310_EventScript_GatePlace_2
# 137 "data/maps/Route310/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, Route310_EventScript_GatePlace_2
# 137 "data/maps/Route310/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, Route310_EventScript_GatePlace_2
# 137 "data/maps/Route310/scripts.pory"
	goto_if_set FLAG_VISITED_LILYCOVE_CITY, Route310_EventScript_GatePlace_2
# 140 "data/maps/Route310/scripts.pory"
	setvar VAR_TEMP_7, 1
Route310_EventScript_GatePlace_1:
	return

Route310_EventScript_GatePlace_2:
# 138 "data/maps/Route310/scripts.pory"
	setvar VAR_TEMP_7, 0
	goto Route310_EventScript_GatePlace_1


Route310_EventScript_Gate::
# 146 "data/maps/Route310/scripts.pory"
	specialvar VAR_RESULT, GetPlayerFacingDirection
# 147 "data/maps/Route310/scripts.pory"
	compare VAR_RESULT, DIR_SOUTH
	goto_if_ne Route310_EventScript_Gate_2
# 150 "data/maps/Route310/scripts.pory"
	lockall
# 151 "data/maps/Route310/scripts.pory"
	playse SE_PIN
# 152 "data/maps/Route310/scripts.pory"
	msgbox Route310_EventScript_Gate_Text_0
# 153 "data/maps/Route310/scripts.pory"
	closemessage
# 154 "data/maps/Route310/scripts.pory"
	applymovement LOCALID_PLAYER, Route310_EventScript_Gate_Movement_0
# 155 "data/maps/Route310/scripts.pory"
	waitmovement 0
# 156 "data/maps/Route310/scripts.pory"
	releaseall
	end

Route310_EventScript_Gate_2:
	end


Route310_EventScript_GatePerson::
# 161 "data/maps/Route310/scripts.pory"
	compare VAR_TEMP_7, 1
	goto_if_eq Route310_EventScript_GatePerson_2
# 164 "data/maps/Route310/scripts.pory"
	msgbox Route310_EventScript_GatePerson_Text_0, MSGBOX_NPC
Route310_EventScript_GatePerson_1:
	end

Route310_EventScript_GatePerson_2:
# 162 "data/maps/Route310/scripts.pory"
	msgbox Route310_EventScript_Gate_Text_0, MSGBOX_NPC
	goto Route310_EventScript_GatePerson_1


# 154 "data/maps/Route310/scripts.pory"
Route310_EventScript_Gate_Movement_0:
# 154 "data/maps/Route310/scripts.pory"
	walk_up
# 154 "data/maps/Route310/scripts.pory"
	face_down
	step_end

Route310_EventScript_Route1_Text_0:
# 10 "data/maps/Route310/scripts.pory"
	.string "I run this route every morning. Builds\n"
	.string "the legs!$"

Route310_EventScript_SiewLan_Text_0:
# 16 "data/maps/Route310/scripts.pory"
	.string "The Rangers let you wander in there all\n"
	.string "day. Take a drink with you.$"

Route310_EventScript_Hassan_Text_0:
# 30 "data/maps/Route310/scripts.pory"
	.string "On a clear day you can see the hotel\n"
	.string "roofs in Juran City.$"

Route310_EventScript_WeiMing_Text_0:
# 44 "data/maps/Route310/scripts.pory"
	.string "The good Bug types all like high ground.\n"
	.string "I don't blame them.$"

Route310_EventScript_UncleBala_Text_0:
# 58 "data/maps/Route310/scripts.pory"
	.string "There's a deep patch under the\n"
	.string "footbridge. That's where the old ones\l"
	.string "sit.$"

Route310_EventScript_Junaid_Text_0:
# 72 "data/maps/Route310/scripts.pory"
	.string "Everybody goes flat out along the\n"
	.string "water and then remembers the hills.$"

Route310_EventScript_MeiFong_Text_0:
# 86 "data/maps/Route310/scripts.pory"
	.string "There's an old man who runs all the way\n"
	.string "up to the Reserve. He passes me twice.$"

Route310_EventScript_Vincent_Text_0:
# 100 "data/maps/Route310/scripts.pory"
	.string "He said he'd be five minutes at the\n"
	.string "casino. That was yesterday.$"

Route310_EventScript_Grace_Text_0:
# 114 "data/maps/Route310/scripts.pory"
	.string "I walk to the first bench, and then I\n"
	.string "turn round. Today I'd like to keep going.$"

Route310_EventScript_Bench_Text_0:
# 127 "data/maps/Route310/scripts.pory"
	.string "They put these lamps in so people could\n"
	.string "walk home from Juran City at night.\l"
	.string "Mostly people walk to it.$"

Route310_EventScript_RouteSign_Text_0:
# 131 "data/maps/Route310/scripts.pory"
	.string "Route 310\n"
	.string "North: East Tosa Reserve\l"
	.string "South: Juran City$"

Route310_EventScript_Gate_Text_0:
# 152 "data/maps/Route310/scripts.pory"
	.string "Hold on! There are some very big\n"
	.string "Pokémon on the Juran road this season.\p"
	.string "We're only letting Trainers through\n"
	.string "once they've got five Badges.$"

Route310_EventScript_GatePerson_Text_0:
# 164 "data/maps/Route310/scripts.pory"
	.string "Straight on for Juran City. Keep to the\n"
	.string "path if you're tired.$"

Route310_Text_SiewLanIntro::
# 20 "data/maps/Route310/scripts.pory"
	.string "You've come out of the Reserve? You've\n"
	.string "got leaves in your hair.$"

Route310_Text_SiewLanDefeat::
# 24 "data/maps/Route310/scripts.pory"
	.string "I'll tell you about the leaves, then.$"

Route310_Text_HassanIntro::
# 34 "data/maps/Route310/scripts.pory"
	.string "Best view on the whole road, and I'm\n"
	.string "standing in it!$"

Route310_Text_HassanDefeat::
# 38 "data/maps/Route310/scripts.pory"
	.string "All right. We can share it.$"

Route310_Text_WeiMingIntro::
# 48 "data/maps/Route310/scripts.pory"
	.string "Top of the hill, top of the hill! I was\n"
	.string "here first!$"

Route310_Text_WeiMingDefeat::
# 52 "data/maps/Route310/scripts.pory"
	.string "Second place is still a place.$"

Route310_Text_UncleBalaIntro::
# 62 "data/maps/Route310/scripts.pory"
	.string "Mind my line. And mind my lunch. And mind\n"
	.string "my Pokémon!$"

Route310_Text_UncleBalaDefeat::
# 66 "data/maps/Route310/scripts.pory"
	.string "You minded all of it but the last bit.$"

Route310_Text_JunaidIntro::
# 76 "data/maps/Route310/scripts.pory"
	.string "I'm not lost. I'm training!$"

Route310_Text_JunaidDefeat::
# 80 "data/maps/Route310/scripts.pory"
	.string "I might be a bit lost.$"

Route310_Text_MeiFongIntro::
# 90 "data/maps/Route310/scripts.pory"
	.string "One lap of the lamps, then breakfast.\n"
	.string "Can you keep up?$"

Route310_Text_MeiFongDefeat::
# 94 "data/maps/Route310/scripts.pory"
	.string "I'll need a bigger breakfast.$"

Route310_Text_VincentIntro::
# 104 "data/maps/Route310/scripts.pory"
	.string "My father's staying at the Grand Juran.\n"
	.string "I'm staying outdoors.$"

Route310_Text_VincentDefeat::
# 108 "data/maps/Route310/scripts.pory"
	.string "I'm going back to the pool.$"

Route310_Text_GraceIntro::
# 118 "data/maps/Route310/scripts.pory"
	.string "It's my lunch hour, and I plan to win\n"
	.string "something in it.$"

Route310_Text_GraceDefeat::
# 122 "data/maps/Route310/scripts.pory"
	.string "I'll put it down as a meeting.$"
