Route308_MapScripts::
# 2 "data/maps/Route308/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, Route308_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

Route308_MapScripts_MAP_SCRIPT_ON_LOAD:
# 3 "data/maps/Route308/scripts.pory"
	callnative RanchTown_DrawEdge
	return


Route308_EventScript_Route1::
# 10 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_Route1_Text_0, MSGBOX_NPC
	return


Route308_EventScript_MdmGoh::
# 15 "data/maps/Route308/scripts.pory"
	trainerbattle_single TRAINER_MDM_GOH_ROUTE308, Route308_Text_MdmGohIntro, Route308_Text_MdmGohDefeat
# 16 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_MdmGoh_Text_0, MSGBOX_AUTOCLOSE
	end


Route308_EventScript_Ravi::
# 29 "data/maps/Route308/scripts.pory"
	trainerbattle_single TRAINER_RAVI_ROUTE308, Route308_Text_RaviIntro, Route308_Text_RaviDefeat
# 30 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_Ravi_Text_0, MSGBOX_AUTOCLOSE
	end


Route308_EventScript_Wayne::
# 43 "data/maps/Route308/scripts.pory"
	trainerbattle_single TRAINER_WAYNE_ROUTE308, Route308_Text_WayneIntro, Route308_Text_WayneDefeat
# 44 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_Wayne_Text_0, MSGBOX_AUTOCLOSE
	end


Route308_EventScript_Amirah::
# 57 "data/maps/Route308/scripts.pory"
	trainerbattle_single TRAINER_AMIRAH_ROUTE308, Route308_Text_AmirahIntro, Route308_Text_AmirahDefeat
# 58 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_Amirah_Text_0, MSGBOX_AUTOCLOSE
	end


Route308_EventScript_BoonKiat::
# 71 "data/maps/Route308/scripts.pory"
	trainerbattle_single TRAINER_BOON_KIAT_ROUTE308, Route308_Text_BoonKiatIntro, Route308_Text_BoonKiatDefeat
# 72 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_BoonKiat_Text_0, MSGBOX_AUTOCLOSE
	end


Route308_EventScript_Dinesh::
# 85 "data/maps/Route308/scripts.pory"
	trainerbattle_single TRAINER_DINESH_ROUTE308, Route308_Text_DineshIntro, Route308_Text_DineshDefeat
# 86 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_Dinesh_Text_0, MSGBOX_AUTOCLOSE
	end


Route308_EventScript_Kenji::
# 99 "data/maps/Route308/scripts.pory"
	trainerbattle_single TRAINER_KENJI_ROUTE308, Route308_Text_KenjiIntro, Route308_Text_KenjiDefeat
# 100 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_Kenji_Text_0, MSGBOX_AUTOCLOSE
	end


Route308_EventScript_AhBeng::
# 113 "data/maps/Route308/scripts.pory"
	trainerbattle_single TRAINER_AH_BENG_ROUTE308, Route308_Text_AhBengIntro, Route308_Text_AhBengDefeat
# 114 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_AhBeng_Text_0, MSGBOX_AUTOCLOSE
	end


Route308_EventScript_Sarah::
# 127 "data/maps/Route308/scripts.pory"
	trainerbattle_single TRAINER_SARAH_ROUTE308, Route308_Text_SarahIntro, Route308_Text_SarahDefeat
# 128 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_Sarah_Text_0, MSGBOX_AUTOCLOSE
	end


Route308_EventScript_Lost::
# 141 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_Lost_Text_0, MSGBOX_NPC
	return


Route308_EventScript_Worker::
# 145 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_Worker_Text_0, MSGBOX_NPC
	return


Route308_EventScript_RouteSign::
# 149 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_RouteSign_Text_0, MSGBOX_SIGN
	return


Route308_EventScript_Tent::
# 153 "data/maps/Route308/scripts.pory"
	msgbox Route308_EventScript_Tent_Text_0, MSGBOX_SIGN
	return


Route308_EventScript_Route1_Text_0:
# 10 "data/maps/Route308/scripts.pory"
	.string "I'm camping out to watch for rare\n"
	.string "Pokémon. Day three. Nothing yet.$"

Route308_EventScript_MdmGoh_Text_0:
# 16 "data/maps/Route308/scripts.pory"
	.string "Changu City eats what we grow, and\n"
	.string "Pinestamp Town argues about the price.$"

Route308_EventScript_Ravi_Text_0:
# 30 "data/maps/Route308/scripts.pory"
	.string "It's always the Lechonk. I don't know\n"
	.string "why I ask anybody else.$"

Route308_EventScript_Wayne_Text_0:
# 44 "data/maps/Route308/scripts.pory"
	.string "Turn left at the crossroads and it's\n"
	.string "flowers all the way to Bura City.$"

Route308_EventScript_Amirah_Text_0:
# 58 "data/maps/Route308/scripts.pory"
	.string "I've got the whole meadow to myself,\n"
	.string "and there's only a road over there to\l"
	.string "spoil it.$"

Route308_EventScript_BoonKiat_Text_0:
# 72 "data/maps/Route308/scripts.pory"
	.string "The stream comes down from the farms.\n"
	.string "That's why the fish here are so well fed.$"

Route308_EventScript_Dinesh_Text_0:
# 86 "data/maps/Route308/scripts.pory"
	.string "You can see four places from up here.\n"
	.string "Five, if you count the camper.$"

Route308_EventScript_Kenji_Text_0:
# 100 "data/maps/Route308/scripts.pory"
	.string "Mind out for the lorries on the way in.\n"
	.string "They won't mind out for you.$"

Route308_EventScript_AhBeng_Text_0:
# 114 "data/maps/Route308/scripts.pory"
	.string "Look in the tall grass, both sides of\n"
	.string "the road. You won't see it. It'll see you.$"

Route308_EventScript_Sarah_Text_0:
# 128 "data/maps/Route308/scripts.pory"
	.string "I told her to turn at the crossroads. I\n"
	.string "didn't tell her which way.$"

Route308_EventScript_Lost_Text_0:
# 141 "data/maps/Route308/scripts.pory"
	.string "North, south, east, west… I've been\n"
	.string "down three of them, and I only wanted a\l"
	.string "sandwich.$"

Route308_EventScript_Worker_Text_0:
# 145 "data/maps/Route308/scripts.pory"
	.string "The verge is closed. Nobody knows why.\n"
	.string "They gave me two cones and a barrier,\l"
	.string "and off they went.$"

Route308_EventScript_RouteSign_Text_0:
# 149 "data/maps/Route308/scripts.pory"
	.string "Route 308\n"
	.string "North: Pinestamp Town\l"
	.string "South: Industrial Park\l"
	.string "West: Changu City\l"
	.string "East: Route 309, for Bura City$"

Route308_EventScript_Tent_Text_0:
# 153 "data/maps/Route308/scripts.pory"
	.string "It's a tent. There's snoring coming from\n"
	.string "inside, but there's nobody in it.$"

Route308_Text_MdmGohIntro::
# 20 "data/maps/Route308/scripts.pory"
	.string "You came in by the gate and shut it\n"
	.string "behind you? Then you can stay for a\l"
	.string "battle.$"

Route308_Text_MdmGohDefeat::
# 24 "data/maps/Route308/scripts.pory"
	.string "Manners and muscle. Good.$"

Route308_Text_RaviIntro::
# 34 "data/maps/Route308/scripts.pory"
	.string "If your Pokémon's been at my wheat,\n"
	.string "we'll settle it here!$"

Route308_Text_RaviDefeat::
# 38 "data/maps/Route308/scripts.pory"
	.string "All right, it wasn't you.$"

Route308_Text_WayneIntro::
# 48 "data/maps/Route308/scripts.pory"
	.string "Pinestamp Town to Bura City before\n"
	.string "lunch! You're my rest stop!$"

Route308_Text_WayneDefeat::
# 52 "data/maps/Route308/scripts.pory"
	.string "That wasn't restful at all.$"

Route308_Text_AmirahIntro::
# 62 "data/maps/Route308/scripts.pory"
	.string "This path doesn't go anywhere quickly.\n"
	.string "Isn't it nice?$"

Route308_Text_AmirahDefeat::
# 66 "data/maps/Route308/scripts.pory"
	.string "Oh, well. Still nice.$"

Route308_Text_BoonKiatIntro::
# 76 "data/maps/Route308/scripts.pory"
	.string "Don't throw stones in. They remember\n"
	.string "who does it.$"

Route308_Text_BoonKiatDefeat::
# 80 "data/maps/Route308/scripts.pory"
	.string "They'll have seen that, too.$"

Route308_Text_DineshIntro::
# 90 "data/maps/Route308/scripts.pory"
	.string "It's a small hill, but it's my hill!$"

Route308_Text_DineshDefeat::
# 94 "data/maps/Route308/scripts.pory"
	.string "It's a bit your hill now.$"

Route308_Text_KenjiIntro::
# 104 "data/maps/Route308/scripts.pory"
	.string "I load lorries all day at the Industrial\n"
	.string "Park. Then I do this!$"

Route308_Text_KenjiDefeat::
# 108 "data/maps/Route308/scripts.pory"
	.string "I should've stayed on the lorries.$"

Route308_Text_AhBengIntro::
# 118 "data/maps/Route308/scripts.pory"
	.string "I've been after a Scyther here for a\n"
	.string "year. Then I got one!$"

Route308_Text_AhBengDefeat::
# 122 "data/maps/Route308/scripts.pory"
	.string "I might need another year.$"

Route308_Text_SarahIntro::
# 132 "data/maps/Route308/scripts.pory"
	.string "I'm waiting for my friend, but she's gone\n"
	.string "the wrong way. Battle?$"

Route308_Text_SarahDefeat::
# 136 "data/maps/Route308/scripts.pory"
	.string "She'd have won that.$"
