Route305_MapScripts::
# 2 "data/maps/Route305/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, Route305_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

Route305_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/Route305/scripts.pory"
	call Route305_EventScript_GatePlace
	return


Route305_EventScript_Route1::
# 10 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_Route1_Text_0, MSGBOX_NPC
	return


Route305_EventScript_Route2::
# 14 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_Route2_Text_0, MSGBOX_NPC
	return


Route305_EventScript_Iskandar::
# 19 "data/maps/Route305/scripts.pory"
	trainerbattle_single TRAINER_ISKANDAR_ROUTE305, Route305_Text_IskandarIntro, Route305_Text_IskandarDefeat
# 20 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_Iskandar_Text_0, MSGBOX_AUTOCLOSE
	end


Route305_EventScript_Rohan::
# 33 "data/maps/Route305/scripts.pory"
	trainerbattle_single TRAINER_ROHAN_ROUTE305, Route305_Text_RohanIntro, Route305_Text_RohanDefeat
# 34 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_Rohan_Text_0, MSGBOX_AUTOCLOSE
	end


Route305_EventScript_Mariam::
# 47 "data/maps/Route305/scripts.pory"
	trainerbattle_single TRAINER_MARIAM_ROUTE305, Route305_Text_MariamIntro, Route305_Text_MariamDefeat
# 48 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_Mariam_Text_0, MSGBOX_AUTOCLOSE
	end


Route305_EventScript_Bryan::
# 61 "data/maps/Route305/scripts.pory"
	trainerbattle_single TRAINER_BRYAN_ROUTE305, Route305_Text_BryanIntro, Route305_Text_BryanDefeat
# 62 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_Bryan_Text_0, MSGBOX_AUTOCLOSE
	end


Route305_EventScript_Deepa::
# 75 "data/maps/Route305/scripts.pory"
	trainerbattle_single TRAINER_DEEPA_ROUTE305, Route305_Text_DeepaIntro, Route305_Text_DeepaDefeat
# 76 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_Deepa_Text_0, MSGBOX_AUTOCLOSE
	end


Route305_EventScript_Jeremy::
# 89 "data/maps/Route305/scripts.pory"
	trainerbattle_single TRAINER_JEREMY_ROUTE305, Route305_Text_JeremyIntro, Route305_Text_JeremyDefeat
# 90 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_Jeremy_Text_0, MSGBOX_AUTOCLOSE
	end


Route305_EventScript_OldTeo::
# 103 "data/maps/Route305/scripts.pory"
	trainerbattle_single TRAINER_OLD_TEO_ROUTE305, Route305_Text_OldTeoIntro, Route305_Text_OldTeoDefeat
# 104 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_OldTeo_Text_0, MSGBOX_AUTOCLOSE
	end


Route305_EventScript_Farah::
# 117 "data/maps/Route305/scripts.pory"
	trainerbattle_single TRAINER_FARAH_ROUTE305, Route305_Text_FarahIntro, Route305_Text_FarahDefeat
# 118 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_Farah_Text_0, MSGBOX_AUTOCLOSE
	end


Route305_EventScript_Kelvin::
# 131 "data/maps/Route305/scripts.pory"
	trainerbattle_single TRAINER_KELVIN_ROUTE305, Route305_Text_KelvinIntro, Route305_Text_KelvinDefeat
# 132 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_Kelvin_Text_0, MSGBOX_AUTOCLOSE
	end


Route305_EventScript_ShuMin::
# 145 "data/maps/Route305/scripts.pory"
	trainerbattle_single TRAINER_SHU_MIN_ROUTE305, Route305_Text_ShuMinIntro, Route305_Text_ShuMinDefeat
# 146 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_ShuMin_Text_0, MSGBOX_AUTOCLOSE
	end


Route305_EventScript_Nearly::
# 159 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_Nearly_Text_0, MSGBOX_NPC
	return


Route305_EventScript_RouteSign::
# 163 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_RouteSign_Text_0, MSGBOX_SIGN
	return


Route305_EventScript_GatePlace::
# 169 "data/maps/Route305/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, Route305_EventScript_GatePlace_2
# 169 "data/maps/Route305/scripts.pory"
	goto_if_set FLAG_BADGE05_GET, Route305_EventScript_GatePlace_2
# 169 "data/maps/Route305/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, Route305_EventScript_GatePlace_2
# 169 "data/maps/Route305/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, Route305_EventScript_GatePlace_2
# 169 "data/maps/Route305/scripts.pory"
	goto_if_set FLAG_BADGE08_GET, Route305_EventScript_GatePlace_2
# 172 "data/maps/Route305/scripts.pory"
	setvar VAR_TEMP_7, 1
Route305_EventScript_GatePlace_1:
	return

Route305_EventScript_GatePlace_2:
# 170 "data/maps/Route305/scripts.pory"
	setvar VAR_TEMP_7, 0
	goto Route305_EventScript_GatePlace_1


Route305_EventScript_Gate::
# 178 "data/maps/Route305/scripts.pory"
	specialvar VAR_RESULT, GetPlayerFacingDirection
# 179 "data/maps/Route305/scripts.pory"
	compare VAR_RESULT, DIR_NORTH
	goto_if_ne Route305_EventScript_Gate_2
# 182 "data/maps/Route305/scripts.pory"
	lockall
# 183 "data/maps/Route305/scripts.pory"
	playse SE_PIN
# 184 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_Gate_Text_0
# 185 "data/maps/Route305/scripts.pory"
	closemessage
# 186 "data/maps/Route305/scripts.pory"
	applymovement LOCALID_PLAYER, Route305_EventScript_Gate_Movement_0
# 187 "data/maps/Route305/scripts.pory"
	waitmovement 0
# 188 "data/maps/Route305/scripts.pory"
	releaseall
	end

Route305_EventScript_Gate_2:
	end


Route305_EventScript_GatePerson::
# 193 "data/maps/Route305/scripts.pory"
	compare VAR_TEMP_7, 1
	goto_if_eq Route305_EventScript_GatePerson_2
# 196 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_GatePerson_Text_0, MSGBOX_NPC
Route305_EventScript_GatePerson_1:
	end

Route305_EventScript_GatePerson_2:
# 194 "data/maps/Route305/scripts.pory"
	msgbox Route305_EventScript_Gate_Text_0, MSGBOX_NPC
	goto Route305_EventScript_GatePerson_1


# 186 "data/maps/Route305/scripts.pory"
Route305_EventScript_Gate_Movement_0:
# 186 "data/maps/Route305/scripts.pory"
	walk_down
# 186 "data/maps/Route305/scripts.pory"
	face_up
	step_end

Route305_EventScript_Route1_Text_0:
# 10 "data/maps/Route305/scripts.pory"
	.string "This route goes on forever! Good thing\n"
	.string "there are Pokémon Centres in every\l"
	.string "town.$"

Route305_EventScript_Route2_Text_0:
# 14 "data/maps/Route305/scripts.pory"
	.string "I've seen Pokémon here that aren't in\n"
	.string "any of my books. Invasive, the Rangers\l"
	.string "said.$"

Route305_EventScript_Iskandar_Text_0:
# 20 "data/maps/Route305/scripts.pory"
	.string "Somebody in a big coat was looking for\n"
	.string "it as well. We didn't talk about it.$"

Route305_EventScript_Rohan_Text_0:
# 34 "data/maps/Route305/scripts.pory"
	.string "The river goes off the edge just along\n"
	.string "there. Look, but don't lean.$"

Route305_EventScript_Mariam_Text_0:
# 48 "data/maps/Route305/scripts.pory"
	.string "People keep telling me how hard this\n"
	.string "road is. I just take it slowly.$"

Route305_EventScript_Bryan_Text_0:
# 62 "data/maps/Route305/scripts.pory"
	.string "I can hear the waterfall from my\n"
	.string "sleeping bag. It makes me need the loo.$"

Route305_EventScript_Deepa_Text_0:
# 76 "data/maps/Route305/scripts.pory"
	.string "They count your Badges at the\n"
	.string "Challenger Gate. They count them twice.$"

Route305_EventScript_Jeremy_Text_0:
# 90 "data/maps/Route305/scripts.pory"
	.string "I've got seven Badges. I came to look at\n"
	.string "the Gate, just to annoy myself.$"

Route305_EventScript_OldTeo_Text_0:
# 104 "data/maps/Route305/scripts.pory"
	.string "Everybody's looking at the League.\n"
	.string "Nobody looks behind them. It's a very\l"
	.string "good view.$"

Route305_EventScript_Farah_Text_0:
# 118 "data/maps/Route305/scripts.pory"
	.string "Round the back of the hill, and mind the\n"
	.string "long grass.$"

Route305_EventScript_Kelvin_Text_0:
# 132 "data/maps/Route305/scripts.pory"
	.string "The lake's very calm. It's the only thing\n"
	.string "on this road that is.$"

Route305_EventScript_ShuMin_Text_0:
# 146 "data/maps/Route305/scripts.pory"
	.string "Heal up first. Everybody forgets.$"

Route305_EventScript_Nearly_Text_0:
# 159 "data/maps/Route305/scripts.pory"
	.string "My brother went through the Gate this\n"
	.string "morning. I said I'd wait here so I\l"
	.string "wouldn't have to watch.$"

Route305_EventScript_RouteSign_Text_0:
# 163 "data/maps/Route305/scripts.pory"
	.string "Route 305\n"
	.string "West: Galangal Forest\l"
	.string "South: Challenger Gate, for the\l"
	.string "Pokémon League$"

Route305_EventScript_Gate_Text_0:
# 184 "data/maps/Route305/scripts.pory"
	.string "Sorry, not this way! It gets wild from\n"
	.string "here to Galangal Forest.\p"
	.string "Come back with four Badges, and I'll\n"
	.string "wave you through.$"

Route305_EventScript_GatePerson_Text_0:
# 196 "data/maps/Route305/scripts.pory"
	.string "Galangal Forest's at the far end. Don't\n"
	.string "wander off the path in there!$"

Route305_Text_IskandarIntro::
# 24 "data/maps/Route305/scripts.pory"
	.string "Did you see it? The rare one, in the\n"
	.string "forest? No? Then battle me!$"

Route305_Text_IskandarDefeat::
# 28 "data/maps/Route305/scripts.pory"
	.string "I'll go back in and look again.$"

Route305_Text_RohanIntro::
# 38 "data/maps/Route305/scripts.pory"
	.string "You came over the top? Good. The\n"
	.string "bottom's for people in a hurry.$"

Route305_Text_RohanDefeat::
# 42 "data/maps/Route305/scripts.pory"
	.string "You'd do well further up.$"

Route305_Text_MariamIntro::
# 52 "data/maps/Route305/scripts.pory"
	.string "There's a lovely breeze up here. My\n"
	.string "Pokémon won't come down.$"

Route305_Text_MariamDefeat::
# 56 "data/maps/Route305/scripts.pory"
	.string "That blew us over.$"

Route305_Text_BryanIntro::
# 66 "data/maps/Route305/scripts.pory"
	.string "This is the best pitch on the route.\n"
	.string "Nobody comes down here!$"

Route305_Text_BryanDefeat::
# 70 "data/maps/Route305/scripts.pory"
	.string "Well, you did.$"

Route305_Text_DeepaIntro::
# 80 "data/maps/Route305/scripts.pory"
	.string "One more hill, and one more river, and\n"
	.string "one more Trainer. That's me.$"

Route305_Text_DeepaDefeat::
# 84 "data/maps/Route305/scripts.pory"
	.string "And you're through.$"

Route305_Text_JeremyIntro::
# 94 "data/maps/Route305/scripts.pory"
	.string "Everyone on this road thinks they'll be\n"
	.string "Champion. Show me why you do!$"

Route305_Text_JeremyDefeat::
# 98 "data/maps/Route305/scripts.pory"
	.string "Now I can see it.$"

Route305_Text_OldTeoIntro::
# 108 "data/maps/Route305/scripts.pory"
	.string "I've been up on this rock since before\n"
	.string "you were born. Come and learn\l"
	.string "something.$"

Route305_Text_OldTeoDefeat::
# 112 "data/maps/Route305/scripts.pory"
	.string "Then I've learnt something, too.$"

Route305_Text_FarahIntro::
# 122 "data/maps/Route305/scripts.pory"
	.string "Running round is quicker than climbing\n"
	.string "over! I've timed it!$"

Route305_Text_FarahDefeat::
# 126 "data/maps/Route305/scripts.pory"
	.string "You slowed me down a lot.$"

Route305_Text_KelvinIntro::
# 136 "data/maps/Route305/scripts.pory"
	.string "I can feel you're about to have a\n"
	.string "battle.$"

Route305_Text_KelvinDefeat::
# 140 "data/maps/Route305/scripts.pory"
	.string "I ought to have felt the rest of it.$"

Route305_Text_ShuMinIntro::
# 150 "data/maps/Route305/scripts.pory"
	.string "You can see the Gate's flags from here.\n"
	.string "Shall we give them something to look\l"
	.string "at?$"

Route305_Text_ShuMinDefeat::
# 154 "data/maps/Route305/scripts.pory"
	.string "You'll look good under those flags.$"
