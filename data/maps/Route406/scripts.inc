Route406_MapScripts::
# 3 "data/maps/Route406/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, Route406_MapScripts_MAP_SCRIPT_ON_LOAD
# 10 "data/maps/Route406/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, Route406_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

Route406_MapScripts_MAP_SCRIPT_ON_LOAD:
# 4 "data/maps/Route406/scripts.pory"
	goto_if_unset FLAG_TEAM_TORRENT_FINISHED, Route406_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

Route406_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 5 "data/maps/Route406/scripts.pory"
	setmetatile 187, 9, 0x0A9, TRUE
# 6 "data/maps/Route406/scripts.pory"
	setmetatile 187, 10, 0x091, TRUE
	return

Route406_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 11 "data/maps/Route406/scripts.pory"
	goto_if_set FLAG_TIKSI_SAW_MURALS, Route406_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

Route406_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 12 "data/maps/Route406/scripts.pory"
	setweather WEATHER_SUNNY
	return


Route406_EventScript_Sign::
# 18 "data/maps/Route406/scripts.pory"
	msgbox Route406_EventScript_Sign_Text_0, MSGBOX_SIGN
	return


Route406_EventScript_SignEast::
# 22 "data/maps/Route406/scripts.pory"
	msgbox Route406_EventScript_SignEast_Text_0, MSGBOX_SIGN
	return


Route406_EventScript_Npc1::
# 26 "data/maps/Route406/scripts.pory"
	lock
# 27 "data/maps/Route406/scripts.pory"
	faceplayer
# 28 "data/maps/Route406/scripts.pory"
	goto_if_set FLAG_TIKSI_SAW_MURALS, Route406_EventScript_Npc1_2
# 31 "data/maps/Route406/scripts.pory"
	msgbox Route406_EventScript_Npc1_Text_1
Route406_EventScript_Npc1_1:
# 33 "data/maps/Route406/scripts.pory"
	release
	return

Route406_EventScript_Npc1_2:
# 29 "data/maps/Route406/scripts.pory"
	msgbox Route406_EventScript_Npc1_Text_0
	goto Route406_EventScript_Npc1_1


Route406_EventScript_Ragna::
# 37 "data/maps/Route406/scripts.pory"
	trainerbattle_single TRAINER_RAGNA, Route406_Text_RagnaIntro, Route406_Text_RagnaDefeat
# 38 "data/maps/Route406/scripts.pory"
	msgbox Route406_Text_RagnaPost, MSGBOX_AUTOCLOSE
	return


Route406_EventScript_Sverre::
# 54 "data/maps/Route406/scripts.pory"
	trainerbattle_single TRAINER_SVERRE, Route406_Text_SverreIntro, Route406_Text_SverreDefeat
# 55 "data/maps/Route406/scripts.pory"
	msgbox Route406_Text_SverrePost, MSGBOX_AUTOCLOSE
	return


Route406_EventScript_Ylva::
# 71 "data/maps/Route406/scripts.pory"
	trainerbattle_single TRAINER_YLVA, Route406_Text_YlvaIntro, Route406_Text_YlvaDefeat
# 72 "data/maps/Route406/scripts.pory"
	msgbox Route406_Text_YlvaPost, MSGBOX_AUTOCLOSE
	return


Route406_EventScript_Aslaug::
# 88 "data/maps/Route406/scripts.pory"
	trainerbattle_single TRAINER_ASLAUG, Route406_Text_AslaugIntro, Route406_Text_AslaugDefeat
# 89 "data/maps/Route406/scripts.pory"
	msgbox Route406_Text_AslaugPost, MSGBOX_AUTOCLOSE
	return


Route406_EventScript_Hakon::
# 105 "data/maps/Route406/scripts.pory"
	trainerbattle_single TRAINER_HAKON, Route406_Text_HakonIntro, Route406_Text_HakonDefeat
# 106 "data/maps/Route406/scripts.pory"
	msgbox Route406_Text_HakonPost, MSGBOX_AUTOCLOSE
	return


Route406_EventScript_Solveig::
# 122 "data/maps/Route406/scripts.pory"
	trainerbattle_single TRAINER_SOLVEIG, Route406_Text_SolveigIntro, Route406_Text_SolveigDefeat
# 123 "data/maps/Route406/scripts.pory"
	msgbox Route406_Text_SolveigPost, MSGBOX_AUTOCLOSE
	return


Route406_EventScript_Sign_Text_0:
# 18 "data/maps/Route406/scripts.pory"
	.string "Route 406\p"
	.string "East: Tanglyn Town. If you can read\n"
	.string "this, the wind has dropped.$"

Route406_EventScript_SignEast_Text_0:
# 22 "data/maps/Route406/scripts.pory"
	.string "Route 406\p"
	.string "West: Route 404. East: Tanglyn Town,\n"
	.string "the town of murals.$"

Route406_EventScript_Npc1_Text_0:
# 29 "data/maps/Route406/scripts.pory"
	.string "Look at that, Outsider. You can see all\n"
	.string "the way along! My mother's never seen\l"
	.string "that. I don't think hers had.$"

Route406_EventScript_Npc1_Text_1:
# 31 "data/maps/Route406/scripts.pory"
	.string "Keep your mouth shut up there,\n"
	.string "Outsider, or you'll eat the road. Tanglyn\l"
	.string "Town's at the far end. Have you seen\l"
	.string "the murals? They're older than Tosa!$"

Route406_Text_RagnaIntro::
# 41 "data/maps/Route406/scripts.pory"
	.string "Stop! Oh. You're a person. I can't see my\n"
	.string "own hand in this, Outsider.$"

Route406_Text_RagnaDefeat::
# 45 "data/maps/Route406/scripts.pory"
	.string "I didn't see that coming either.$"

Route406_Text_RagnaPost::
# 49 "data/maps/Route406/scripts.pory"
	.string "When you can't see the path, follow the\n"
	.string "foot of the cliff. Only the cliff stays\l"
	.string "where it is.$"

Route406_Text_SverreIntro::
# 58 "data/maps/Route406/scripts.pory"
	.string "There's a wall under this dust. A whole\n"
	.string "wall, Outsider, all the way to Tanglyn!\l"
	.string "Who were they keeping out?$"

Route406_Text_SverreDefeat::
# 62 "data/maps/Route406/scripts.pory"
	.string "Or keeping in…$"

Route406_Text_SverrePost::
# 66 "data/maps/Route406/scripts.pory"
	.string "I've found forty paces of it. The dust\n"
	.string "takes back ten every night.$"

Route406_Text_YlvaIntro::
# 75 "data/maps/Route406/scripts.pory"
	.string "Drifblim go over this ridge in the\n"
	.string "hundreds, Outsider, all the one way. I\l"
	.string "count them. You've made me lose count!$"

Route406_Text_YlvaDefeat::
# 79 "data/maps/Route406/scripts.pory"
	.string "Four hundred and… no.$"

Route406_Text_YlvaPost::
# 83 "data/maps/Route406/scripts.pory"
	.string "They always go east. Nobody's ever seen\n"
	.string "one come back.$"

Route406_Text_AslaugIntro::
# 92 "data/maps/Route406/scripts.pory"
	.string "The dust isn't empty, Outsider. It's\n"
	.string "listening. Let's give it something to\l"
	.string "hear.$"

Route406_Text_AslaugDefeat::
# 96 "data/maps/Route406/scripts.pory"
	.string "It heard.$"

Route406_Text_AslaugPost::
# 100 "data/maps/Route406/scripts.pory"
	.string "My grandmother said the giants breathe\n"
	.string "out, and that's the dust. She was right\l"
	.string "about most things.$"

Route406_Text_HakonIntro::
# 109 "data/maps/Route406/scripts.pory"
	.string "I train in the wind. It hits back, and it\n"
	.string "never gets tired. Do you, Outsider?$"

Route406_Text_HakonDefeat::
# 113 "data/maps/Route406/scripts.pory"
	.string "You don't. Good.$"

Route406_Text_HakonPost::
# 117 "data/maps/Route406/scripts.pory"
	.string "A wall of rock on one side and a wall of\n"
	.string "dust on the other. It's the best\l"
	.string "training hall in Tiksi.$"

Route406_Text_SolveigIntro::
# 126 "data/maps/Route406/scripts.pory"
	.string "Tanglyn's past the broken wall. You've\n"
	.string "walked the whole road for it, Outsider.\l"
	.string "One more.$"

Route406_Text_SolveigDefeat::
# 130 "data/maps/Route406/scripts.pory"
	.string "Go and sit down. You've earned it.$"

Route406_Text_SolveigPost::
# 134 "data/maps/Route406/scripts.pory"
	.string "Go and see the murals. Then walk back\n"
	.string "this way. You'll understand when you do.$"
