SixIsland_Gym_Stage_MapScripts::
# 3 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, SixIsland_Gym_Stage_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
	.byte 0

SixIsland_Gym_Stage_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 4 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	map_script_2 VAR_TEMP_8, 0, SixIsland_Gym_EventScript_TurnNorth
	.2byte 0


SixIsland_Gym_Stage_EventScript_Lucy::
# 9 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	trainerbattle_single TRAINER_LEADER_LUCY, SixIsland_Gym_Stage_Text_Intro, SixIsland_Gym_Stage_Text_Defeat, SixIsland_Gym_Stage_EventScript_Defeated, NO_MUSIC
# 10 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	msgbox SixIsland_Gym_Stage_EventScript_Lucy_Text_0, MSGBOX_AUTOCLOSE
	end


SixIsland_Gym_Stage_EventScript_Defeated::
# 15 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	setflag FLAG_SEVII_BADGE06_GET
# 16 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	settrainerflag TRAINER_HOLLIS
# 17 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	settrainerflag TRAINER_CICELY
# 18 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	settrainerflag TRAINER_THADDEUS
# 19 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	settrainerflag TRAINER_UNA_AND_KIT
# 20 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	message SixIsland_Gym_Stage_EventScript_Defeated_Text_0
# 21 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	waitmessage
# 22 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 23 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	waitfanfare
# 24 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	msgbox SixIsland_Gym_Stage_EventScript_Defeated_Text_1
# 25 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	giveitem ITEM_BRIGHT_POWDER
# 26 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	msgbox SixIsland_Gym_Stage_EventScript_Defeated_Text_2
# 27 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	release
	end


SixIsland_Gym_Stage_EventScript_Counter::
# 40 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	lockall
# 41 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE06_GET, SixIsland_Gym_Stage_EventScript_Counter_2
# 44 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	msgbox SixIsland_Gym_Stage_EventScript_Counter_Text_1
SixIsland_Gym_Stage_EventScript_Counter_1:
# 46 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	releaseall
	end

SixIsland_Gym_Stage_EventScript_Counter_2:
# 42 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	msgbox SixIsland_Gym_Stage_EventScript_Counter_Text_0
	goto SixIsland_Gym_Stage_EventScript_Counter_1


SixIsland_Gym_Stage_EventScript_Lucy_Text_0:
# 10 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	.string "They were back last night. At the ruin.\n"
	.string "Two lights went in.\p"
	.string "One came out.\p"
	.string "…\p"
	.string "I'm not bored any more. It's worse.$"

SixIsland_Gym_Stage_EventScript_Defeated_Text_0:
# 20 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	.string "{PLAYER} received the Chitin Badge\n"
	.string "from Lucy!$"

SixIsland_Gym_Stage_EventScript_Defeated_Text_1:
# 24 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	.string "Here. It's shed, not plucked. I asked\n"
	.string "the Heracross.\p"
	.string "This too. The Butterfree makes it.$"

SixIsland_Gym_Stage_EventScript_Defeated_Text_2:
# 26 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	.string "That's four things you've beaten me at.\p"
	.string "…\p"
	.string "I ran the Battle Pike, before. Nobody\n"
	.string "beat me, so I stopped. Then nobody even\l"
	.string "tried.\p"
	.string "This was better.\p"
	.string "About the ruin. I haven't told anybody\n"
	.string "else. If you find out who has that key,\l"
	.string "come and tell me.\p"
	.string "I'll have a battle ready.$"

SixIsland_Gym_Stage_EventScript_Counter_Text_0:
# 42 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	.string "It's a Grand Table counter. The needle's\n"
	.string "hard over in the red.\p"
	.string "Somebody has hung a square of silk over\n"
	.string "the dial. The glow comes straight\l"
	.string "through it.$"

SixIsland_Gym_Stage_EventScript_Counter_Text_1:
# 44 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	.string "It's a Grand Table counter. The needle's\n"
	.string "in the green. A small Shuckle-shaped\l"
	.string "dent in the top suggests that it's warm.$"

SixIsland_Gym_Stage_Text_Intro::
# 31 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	.string "You chose well. Or badly. It's the same\n"
	.string "curtain, in the end.\p"
	.string "…\p"
	.string "I was going to say more. Never mind.\p"
	.string "Begin.$"

SixIsland_Gym_Stage_Text_Defeat::
# 35 "data/maps/SixIsland_Gym_Stage/scripts.pory"
	.string "…Oh.\p"
	.string "Good.$"
