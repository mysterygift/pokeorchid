FiveIsland_MemorialPillar_MapScripts::
# 2 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FiveIsland_MemorialPillar_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

FiveIsland_MemorialPillar_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE05_GET, FiveIsland_MemorialPillar_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
FiveIsland_MemorialPillar_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 7 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_GYM_OPEN
	goto_if_lt FiveIsland_MemorialPillar_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
	return

FiveIsland_MemorialPillar_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 5 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	setflag FLAG_TEMP_11
	goto FiveIsland_MemorialPillar_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

FiveIsland_MemorialPillar_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 8 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	setflag FLAG_TEMP_12
	return


FiveIsland_MemorialPillar_EventScript_MemorialMan::
# 14 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	lock
# 15 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	faceplayer
# 16 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_GYM_OPEN
	goto_if_ge FiveIsland_MemorialPillar_EventScript_MemorialMan_2
# 21 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	goto_if_unset FLAG_SEVII_LEAGUE_SIGNED, FiveIsland_MemorialPillar_EventScript_MemorialMan_5
# 26 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_CAVE
	goto_if_eq FiveIsland_MemorialPillar_EventScript_MemorialMan_8
# 31 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	compare VAR_SEVII_FIVE, 0
	goto_if_eq FiveIsland_MemorialPillar_EventScript_MemorialMan_11
FiveIsland_MemorialPillar_EventScript_MemorialMan_10:
# 35 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	msgbox FiveIsland_MemorialPillar_EventScript_MemorialMan_Text_4
# 36 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	release
	end

FiveIsland_MemorialPillar_EventScript_MemorialMan_2:
# 17 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	msgbox FiveIsland_MemorialPillar_EventScript_MemorialMan_Text_0
# 18 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	release
	end

FiveIsland_MemorialPillar_EventScript_MemorialMan_5:
# 22 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	msgbox FiveIsland_MemorialPillar_EventScript_MemorialMan_Text_1
# 23 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	release
	end

FiveIsland_MemorialPillar_EventScript_MemorialMan_8:
# 27 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	msgbox FiveIsland_MemorialPillar_EventScript_MemorialMan_Text_2
# 28 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	release
	end

FiveIsland_MemorialPillar_EventScript_MemorialMan_11:
# 32 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	msgbox FiveIsland_MemorialPillar_EventScript_MemorialMan_Text_3
# 33 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	setvar VAR_SEVII_FIVE, SEVII_FIVE_ASKED
	goto FiveIsland_MemorialPillar_EventScript_MemorialMan_10


FiveIsland_MemorialPillar_EventScript_Surveyor::
# 41 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	lock
# 42 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	faceplayer
# 43 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	compare VAR_SEVII_FIVE, SEVII_FIVE_GYM_OPEN
	goto_if_ge FiveIsland_MemorialPillar_EventScript_Surveyor_2
# 46 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	msgbox FiveIsland_MemorialPillar_EventScript_Surveyor_Text_1
FiveIsland_MemorialPillar_EventScript_Surveyor_1:
# 48 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	release
	end

FiveIsland_MemorialPillar_EventScript_Surveyor_2:
# 44 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	msgbox FiveIsland_MemorialPillar_EventScript_Surveyor_Text_0
	goto FiveIsland_MemorialPillar_EventScript_Surveyor_1


FiveIsland_MemorialPillar_EventScript_Spirit::
# 53 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	lockall
# 54 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	playse SE_M_CONFUSE_RAY
# 55 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	msgbox FiveIsland_MemorialPillar_EventScript_Spirit_Text_0
# 56 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	releaseall
	end


FiveIsland_MemorialPillar_EventScript_Milo::
# 61 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	trainerbattle_single TRAINER_SEVII_MILO, FiveIsland_MemorialPillar_Text_MiloIntro, FiveIsland_MemorialPillar_Text_MiloDefeat
# 62 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	msgbox FiveIsland_MemorialPillar_Text_MiloPost, MSGBOX_AUTOCLOSE
	return


FiveIsland_MemorialPillar_EventScript_Chaz::
# 78 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	trainerbattle_single TRAINER_SEVII_CHAZ, FiveIsland_MemorialPillar_Text_ChazIntro, FiveIsland_MemorialPillar_Text_ChazDefeat
# 79 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	msgbox FiveIsland_MemorialPillar_Text_ChazPost, MSGBOX_AUTOCLOSE
	return


FiveIsland_MemorialPillar_EventScript_Harold::
# 95 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	trainerbattle_single TRAINER_SEVII_HAROLD, FiveIsland_MemorialPillar_Text_HaroldIntro, FiveIsland_MemorialPillar_Text_HaroldDefeat
# 96 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	msgbox FiveIsland_MemorialPillar_Text_HaroldPost, MSGBOX_AUTOCLOSE
	return


FiveIsland_MemorialPillar_EventScript_Memorial::
# 112 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	msgbox FiveIsland_MemorialPillar_EventScript_Memorial_Text_0, MSGBOX_SIGN
	return


FiveIsland_MemorialPillar_EventScript_MemorialMan_Text_0:
# 17 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "They came back on their own, just after\n"
	.string "dark. Round and round, as if they'd\l"
	.string "never been away.\p"
	.string "Thank you. I don't know which one is\n"
	.string "mine. I say good evening to all of them,\l"
	.string "to be safe.$"

FiveIsland_MemorialPillar_EventScript_MemorialMan_Text_1:
# 22 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "I come every day to polish this pillar\n"
	.string "for my old partner. It helps me\l"
	.string "remember.$"

FiveIsland_MemorialPillar_EventScript_MemorialMan_Text_2:
# 27 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "You found him? Oh, that's good news. And\n"
	.string "he's gone on to the resort? Then so\l"
	.string "should you. He's no good at being cross\l"
	.string "with people.$"

FiveIsland_MemorialPillar_EventScript_MemorialMan_Text_3:
# 32 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "I come every day to polish this pillar\n"
	.string "for my old partner.\p"
	.string "There used to be lights here of an\n"
	.string "evening. Little ones, going round and\l"
	.string "round the stone. We all liked to think we\l"
	.string "knew who they were.\p"
	.string "They went last week. They went in a line,\n"
	.string "out over the sea to the north, as if\l"
	.string "somebody had hold of a string.$"

FiveIsland_MemorialPillar_EventScript_MemorialMan_Text_4:
# 35 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "Morty followed them to Lost Cave, out\n"
	.string "past Resort Gorgeous. That's our Gym\l"
	.string "Leader. Purple scarf, and never in a\l"
	.string "hurry.\p"
	.string "He ought to be back by now. It's easy to\n"
	.string "go round in circles in there.\p"
	.string "My partner never did. She'd look at the\n"
	.string "rocks in a room, and off she'd go. Three\l"
	.string "for the east, she had it. Like the hours\l"
	.string "on a clock.$"

FiveIsland_MemorialPillar_EventScript_Surveyor_Text_0:
# 44 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "Grand Table still wants it moved. I've\n"
	.string "told them the ground's too hard.\p"
	.string "It isn't. But one of those lights sat on\n"
	.string "my tape measure last night, and I\l"
	.string "haven't liked to mention it to the\l"
	.string "office.$"

FiveIsland_MemorialPillar_EventScript_Surveyor_Text_1:
# 46 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "Good morning! I'm from Grand Table.\n"
	.string "You'd have the finest view in the\l"
	.string "islands from our terrace, if it weren't\l"
	.string "for this stone. So we've offered to\l"
	.string "move it. Only thirty metres!\p"
	.string "I thought people would shout at me.\n"
	.string "They've brought me sandwiches. It's\l"
	.string "making it very hard to measure.$"

FiveIsland_MemorialPillar_EventScript_Spirit_Text_0:
# 55 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "It dips, once, as if it knew you, and\n"
	.string "goes on round the pillar.$"

FiveIsland_MemorialPillar_EventScript_Memorial_Text_0:
# 112 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "Here we remember the Pokémon who\n"
	.string "walked with us.\p"
	.string "The stone is clean, and somebody has\n"
	.string "just polished it.$"

FiveIsland_MemorialPillar_Text_MiloIntro::
# 65 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "Look up! No, higher! That's my team!$"

FiveIsland_MemorialPillar_Text_MiloDefeat::
# 69 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "Come down, everybody. Well flown.$"

FiveIsland_MemorialPillar_Text_MiloPost::
# 73 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "I bring them up here to say hello to my\n"
	.string "first Pidgey. It'd have liked you.$"

FiveIsland_MemorialPillar_Text_ChazIntro::
# 82 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "The wind off the sea is perfect for\n"
	.string "flying!$"

FiveIsland_MemorialPillar_Text_ChazDefeat::
# 86 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "And there goes the wind.$"

FiveIsland_MemorialPillar_Text_ChazPost::
# 90 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "People come here to remember Pokémon\n"
	.string "they've lost. Nobody minds if you talk\l"
	.string "out loud.$"

FiveIsland_MemorialPillar_Text_HaroldIntro::
# 99 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "Hoo! Did you hear that? That wasn't me!$"

FiveIsland_MemorialPillar_Text_HaroldDefeat::
# 103 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "Hoo dear.$"

FiveIsland_MemorialPillar_Text_HaroldPost::
# 107 "data/maps/FiveIsland_MemorialPillar/scripts.pory"
	.string "Noctowl won't sit near that fellow with\n"
	.string "the tape measure. I'd listen to a\l"
	.string "Noctowl.$"
