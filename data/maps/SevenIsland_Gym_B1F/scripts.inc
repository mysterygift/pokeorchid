SevenIsland_Gym_B1F_MapScripts::
# 3 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 14 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, SevenIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_LOAD
# 17 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, SevenIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

SevenIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	setflag FLAG_SYS_USE_STRENGTH
# 5 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	goto_if_set FLAG_SEVII_BOULDER_DOOR, SevenIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
SevenIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 10 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_KEY
	goto_if_eq SevenIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
# 10 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_RUINS
	goto_if_eq SevenIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
	return

SevenIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 6 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	setobjectxyperm LOCALID_BOULDER_FLOORS_LOW1, 5, 11
# 7 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	setobjectxyperm LOCALID_BOULDER_FLOORS_LOW2, 4, 10
	goto SevenIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

SevenIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 11 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	setflag FLAG_TEMP_11
	return

SevenIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_LOAD:
# 15 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	callnative SeviiBoulderFloors_Draw
	return

SevenIsland_Gym_B1F_MapScripts_MAP_SCRIPT_ON_RESUME:
# 18 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	setflag FLAG_SYS_USE_STRENGTH
	return


SevenIsland_Gym_B1F_EventScript_Switch::
# 24 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	lockall
# 25 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	playse SE_SWITCH
# 26 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	waitse
# 27 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	callnative SeviiBoulderFloors_Switch
# 28 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq SevenIsland_Gym_B1F_EventScript_Switch_2
# 42 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	goto_if_unset FLAG_SEVII_BOULDER_DOOR, SevenIsland_Gym_B1F_EventScript_Switch_3
SevenIsland_Gym_B1F_EventScript_Switch_1:
# 45 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	releaseall
	end

SevenIsland_Gym_B1F_EventScript_Switch_2:
# 29 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	delay 20
# 30 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	playse SE_M_ROCK_THROW
# 31 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	setvar VAR_0x8004, 1
# 32 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	setvar VAR_0x8005, 1
# 33 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	setvar VAR_0x8006, 10
# 34 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	setvar VAR_0x8007, 4
# 35 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	special ShakeCamera
# 36 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	waitstate
# 37 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	callnative SeviiBoulderFloors_Draw
# 38 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	special DrawWholeMapView
# 39 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	playse SE_DOOR
# 40 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	waitse
# 41 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	msgbox SevenIsland_Gym_B1F_EventScript_Switch_Text_0
	goto SevenIsland_Gym_B1F_EventScript_Switch_1

SevenIsland_Gym_B1F_EventScript_Switch_3:
# 43 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	msgbox SevenIsland_Gym_B1F_EventScript_Switch_Text_1
	goto SevenIsland_Gym_B1F_EventScript_Switch_1


SevenIsland_Gym_B1F_EventScript_Door::
# 50 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	goto_if_unset FLAG_SEVII_BOULDER_DOOR, SevenIsland_Gym_B1F_EventScript_Door_2
SevenIsland_Gym_B1F_EventScript_Door_1:
	end

SevenIsland_Gym_B1F_EventScript_Door_2:
# 51 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	msgbox SevenIsland_Gym_B1F_EventScript_Door_Text_0, MSGBOX_SIGN
	goto SevenIsland_Gym_B1F_EventScript_Door_1


SevenIsland_Gym_B1F_EventScript_Monolith::
# 57 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	msgbox SevenIsland_Gym_B1F_EventScript_Monolith_Text_0, MSGBOX_SIGN
	return


SevenIsland_Gym_B1F_EventScript_Counter::
# 61 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	lockall
# 62 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE07_GET, SevenIsland_Gym_B1F_EventScript_Counter_2
# 65 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	msgbox SevenIsland_Gym_B1F_EventScript_Counter_Text_1
SevenIsland_Gym_B1F_EventScript_Counter_1:
# 67 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	releaseall
	end

SevenIsland_Gym_B1F_EventScript_Counter_2:
# 63 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	msgbox SevenIsland_Gym_B1F_EventScript_Counter_Text_0
	goto SevenIsland_Gym_B1F_EventScript_Counter_1


SevenIsland_Gym_B1F_EventScript_Crag::
# 74 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	trainerbattle_single TRAINER_LEADER_CRAG, SevenIsland_Gym_B1F_Text_Intro, SevenIsland_Gym_B1F_Text_Defeat, SevenIsland_Gym_B1F_EventScript_Defeated, NO_MUSIC
# 75 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_KEY
	goto_if_eq SevenIsland_Gym_B1F_EventScript_Crag_2
# 79 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	msgbox SevenIsland_Gym_B1F_EventScript_Crag_Text_1, MSGBOX_AUTOCLOSE
	end

SevenIsland_Gym_B1F_EventScript_Crag_2:
# 76 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	msgbox SevenIsland_Gym_B1F_EventScript_Crag_Text_0, MSGBOX_AUTOCLOSE
	end


SevenIsland_Gym_B1F_EventScript_Defeated::
# 84 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	setflag FLAG_SEVII_BADGE07_GET
# 85 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	settrainerflag TRAINER_BRANNOC
# 86 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	settrainerflag TRAINER_OSSIAN
# 87 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	settrainerflag TRAINER_DIGBY
# 88 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	setvar VAR_SEVII_SEVEN, SEVII_SEVEN_KEY
# 89 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	message SevenIsland_Gym_B1F_EventScript_Defeated_Text_0
# 90 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	waitmessage
# 91 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 92 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	waitfanfare
# 93 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	msgbox SevenIsland_Gym_B1F_EventScript_Defeated_Text_1
# 94 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	giveitem ITEM_ROCKY_HELMET
# 95 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	msgbox SevenIsland_Gym_B1F_EventScript_Defeated_Text_2
# 96 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	release
	end


SevenIsland_Gym_B1F_EventScript_Ossian::
# 111 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	trainerbattle_single TRAINER_OSSIAN, SevenIsland_Gym_B1F_Text_OssianIntro, SevenIsland_Gym_B1F_Text_OssianDefeat
# 112 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	msgbox SevenIsland_Gym_B1F_EventScript_Ossian_Text_0, MSGBOX_AUTOCLOSE
	end


SevenIsland_Gym_B1F_EventScript_Digby::
# 125 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	trainerbattle_single TRAINER_DIGBY, SevenIsland_Gym_B1F_Text_DigbyIntro, SevenIsland_Gym_B1F_Text_DigbyDefeat
# 126 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	msgbox SevenIsland_Gym_B1F_EventScript_Digby_Text_0, MSGBOX_AUTOCLOSE
	end


SevenIsland_Gym_B1F_EventScript_Switch_Text_0:
# 41 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "Both switches are down. The stone door\n"
	.string "sank into the floor!$"

SevenIsland_Gym_B1F_EventScript_Switch_Text_1:
# 43 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "The switch went down under the boulder.\n"
	.string "Something behind the wall moved, but\l"
	.string "only halfway.$"

SevenIsland_Gym_B1F_EventScript_Door_Text_0:
# 51 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "It's a stone door with two rings cut in\n"
	.string "it, one above the other. There's no\l"
	.string "handle.$"

SevenIsland_Gym_B1F_EventScript_Monolith_Text_0:
# 57 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "It's a single piece of canyon stone, as\n"
	.string "tall as a person. It's a little warm.$"

SevenIsland_Gym_B1F_EventScript_Counter_Text_0:
# 63 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "It's a Grand Table counter. The needle's\n"
	.string "hard over in the red.\p"
	.string "The box is humming, and the stone it\n"
	.string "stands on is humming back.$"

SevenIsland_Gym_B1F_EventScript_Counter_Text_1:
# 65 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "It's a Grand Table counter. The needle's\n"
	.string "in the green. Somebody has been using\l"
	.string "the top of it to sharpen a chisel.$"

SevenIsland_Gym_B1F_EventScript_Crag_Text_0:
# 76 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "Tanoby Key, then. It's the little cave in\n"
	.string "Sevault Canyon, just south of where\l"
	.string "they were digging.\p"
	.string "I'll be along. I walk at the speed I walk.$"

SevenIsland_Gym_B1F_EventScript_Crag_Text_1:
# 79 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "Dry in the canyon today. Good day for\n"
	.string "granite. Sandstone won't thank you for\l"
	.string "it.\p"
	.string "Grand Table wrote to me, by the way.\n"
	.string "They've put the hotel off. I've put the\l"
	.string "letter under a table leg. It had a\l"
	.string "wobble.$"

SevenIsland_Gym_B1F_EventScript_Defeated_Text_0:
# 89 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "{PLAYER} received the Monolith Badge\n"
	.string "from Crag!$"

SevenIsland_Gym_B1F_EventScript_Defeated_Text_1:
# 93 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "Cut it myself. Took eleven days. It's\n"
	.string "small, and small things are hard.\p"
	.string "Here's something else. I was carving a\n"
	.string "doorstop, and it came out as a hat.$"

SevenIsland_Gym_B1F_EventScript_Defeated_Text_2:
# 95 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "Did you feel that, at the end? When the\n"
	.string "last one fell, the floor hummed. Louder\l"
	.string "than the canyon did.\p"
	.string "It does that after every battle in\n"
	.string "here. It never used to.\p"
	.string "There's an old answer to that, if it's\n"
	.string "the question I think it is. It's cut into\l"
	.string "the walls at Tanoby Ruins. Seven\l"
	.string "chambers, shut since before my family\l"
	.string "had a name.\p"
	.string "We've looked after the ruins ever since,\n"
	.string "and we've never once been in. My\l"
	.string "grandmother said they'd open when\l"
	.string "somebody needed to read them.\p"
	.string "Meet me at Tanoby Key. It's the little\n"
	.string "cave in Sevault Canyon. Bring both arms.$"

SevenIsland_Gym_B1F_EventScript_Ossian_Text_0:
# 112 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "Three holes up there, and three places\n"
	.string "to land down here. From one of them,\l"
	.string "there's no shifting a boulder anywhere\l"
	.string "useful. I'd go and look at all three from\l"
	.string "below!$"

SevenIsland_Gym_B1F_EventScript_Digby_Text_0:
# 126 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "Crag's family have looked after Tanoby\n"
	.string "Ruins for longer than anyone's kept\l"
	.string "count. They don't dig there. They sweep\l"
	.string "it.$"

SevenIsland_Gym_B1F_Text_Intro::
# 100 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "You got here, then. I heard them come\n"
	.string "down. One. Then the other. Nice, even\l"
	.string "landings.\p"
	.string "People hurry stone, and it cracks. You\n"
	.string "didn't hurry. That's most of it.\p"
	.string "I'm Crag. I cut stone, and I look after\n"
	.string "this Gym. It was a cave, and I tidied it.\p"
	.string "My Pokémon aren't quick either. They've\n"
	.string "never seen the need. Shall we?$"

SevenIsland_Gym_B1F_Text_Defeat::
# 104 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "Hm. Clean break.$"

SevenIsland_Gym_B1F_Text_OssianIntro::
# 116 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "Mind your head! They come down without\n"
	.string "any warning. So do I!$"

SevenIsland_Gym_B1F_Text_OssianDefeat::
# 120 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "Landed badly.$"

SevenIsland_Gym_B1F_Text_DigbyIntro::
# 130 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "I came to Seven Island to dig up the\n"
	.string "ruins. Crag asked me, very politely, not\l"
	.string "to. Now I dust the monoliths. Wait,\l"
	.string "where are you going?$"

SevenIsland_Gym_B1F_Text_DigbyDefeat::
# 134 "data/maps/SevenIsland_Gym_B1F/scripts.pory"
	.string "Dust to dust.$"
