SevenIsland_Gym_1F_MapScripts::
# 5 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, SevenIsland_Gym_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 10 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, SevenIsland_Gym_1F_MapScripts_MAP_SCRIPT_ON_LOAD
# 13 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, SevenIsland_Gym_1F_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

SevenIsland_Gym_1F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 7 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	setflag FLAG_SYS_USE_STRENGTH
# 8 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	callnative SeviiBoulderFloors_Enter
	return

SevenIsland_Gym_1F_MapScripts_MAP_SCRIPT_ON_LOAD:
# 11 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	callnative SeviiBoulderFloors_Draw
	return

SevenIsland_Gym_1F_MapScripts_MAP_SCRIPT_ON_RESUME:
# 14 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	setflag FLAG_SYS_USE_STRENGTH
	return


SevenIsland_Gym_1F_EventScript_Guide::
# 19 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	lock
# 20 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	faceplayer
# 21 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_KEY
	goto_if_eq SevenIsland_Gym_1F_EventScript_Guide_2
# 23 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	compare VAR_SEVII_SEVEN, SEVII_SEVEN_RUINS
	goto_if_eq SevenIsland_Gym_1F_EventScript_Guide_3
# 25 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE07_GET, SevenIsland_Gym_1F_EventScript_Guide_4
# 27 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BOULDER_DOOR, SevenIsland_Gym_1F_EventScript_Guide_5
# 30 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	msgbox SevenIsland_Gym_1F_EventScript_Guide_Text_4
SevenIsland_Gym_1F_EventScript_Guide_1:
# 32 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	release
	end

SevenIsland_Gym_1F_EventScript_Guide_2:
# 22 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	msgbox SevenIsland_Gym_1F_EventScript_Guide_Text_0
	goto SevenIsland_Gym_1F_EventScript_Guide_1

SevenIsland_Gym_1F_EventScript_Guide_3:
# 24 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	msgbox SevenIsland_Gym_1F_EventScript_Guide_Text_1
	goto SevenIsland_Gym_1F_EventScript_Guide_1

SevenIsland_Gym_1F_EventScript_Guide_4:
# 26 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	msgbox SevenIsland_Gym_1F_EventScript_Guide_Text_2
	goto SevenIsland_Gym_1F_EventScript_Guide_1

SevenIsland_Gym_1F_EventScript_Guide_5:
# 28 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	msgbox SevenIsland_Gym_1F_EventScript_Guide_Text_3
	goto SevenIsland_Gym_1F_EventScript_Guide_1


SevenIsland_Gym_1F_EventScript_Statue::
# 37 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE07_GET, SevenIsland_Gym_1F_EventScript_Statue_1
# 40 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	msgbox SevenIsland_Gym_1F_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

SevenIsland_Gym_1F_EventScript_Statue_1:
# 38 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	msgbox SevenIsland_Gym_1F_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


SevenIsland_Gym_1F_EventScript_Brannoc::
# 45 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	trainerbattle_single TRAINER_BRANNOC, SevenIsland_Gym_1F_Text_BrannocIntro, SevenIsland_Gym_1F_Text_BrannocDefeat
# 46 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	msgbox SevenIsland_Gym_1F_EventScript_Brannoc_Text_0, MSGBOX_AUTOCLOSE
	end


SevenIsland_Gym_1F_EventScript_Guide_Text_0:
# 22 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	.string "The Monolith Badge! Crag shook my hand\n"
	.string "on the way out. I can nearly feel my\l"
	.string "fingers again.\p"
	.string "That was the way to Tanoby Key, if\n"
	.string "you're wondering. It's the little cave in\l"
	.string "Sevault Canyon.$"

SevenIsland_Gym_1F_EventScript_Guide_Text_1:
# 24 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	.string "Crag's down at Tanoby Ruins. The\n"
	.string "chambers are open! I'd go and look, but\l"
	.string "somebody has to mind the boulders.$"

SevenIsland_Gym_1F_EventScript_Guide_Text_2:
# 26 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	.string "It's good to have Crag back downstairs.\n"
	.string "The stones look happier. Don't ask me\l"
	.string "how I know.$"

SevenIsland_Gym_1F_EventScript_Guide_Text_3:
# 28 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	.string "You've got the door open! It'll stay\n"
	.string "that way, so take your time.\p"
	.string "Crag uses Rock-type Pokémon. Water and\n"
	.string "Grass moves are your friends!$"

SevenIsland_Gym_1F_EventScript_Guide_Text_4:
# 30 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	.string "Hey, Champion! Welcome to the Boulder\n"
	.string "Floors. Crag cut those boulders so\l"
	.string "round that anyone can push them. You\l"
	.string "won't need Strength.\p"
	.string "There's a stone door downstairs, and\n"
	.string "two switches in front of it. Something\l"
	.string "heavy has to sit on each.\p"
	.string "The heavy things are up here. The way\n"
	.string "down for a boulder is a hole, and there\l"
	.string "are three. One's no use at all!\p"
	.string "If it goes wrong, walk out to the town\n"
	.string "and come back in. Crag puts everything\l"
	.string "back. You can jump down a hole yourself,\l"
	.string "too. It doesn't hurt much.\p"
	.string "Crag uses Rock-type Pokémon. Water and\n"
	.string "Grass moves are your friends!$"

SevenIsland_Gym_1F_EventScript_Statue_Text_0:
# 38 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	.string "Seven Island Pokémon Gym\p"
	.string "Crag's certified Trainers:\n"
	.string "{PLAYER}$"

SevenIsland_Gym_1F_EventScript_Statue_Text_1:
# 40 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	.string "Seven Island Pokémon Gym\p"
	.string "Crag's certified Trainers:\n"
	.string "None yet.$"

SevenIsland_Gym_1F_EventScript_Brannoc_Text_0:
# 46 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	.string "Walk all the way round a boulder before\n"
	.string "you lean on it. You can push, but you\l"
	.string "can't pull.$"

SevenIsland_Gym_1F_Text_BrannocIntro::
# 50 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	.string "Every morning I push that boulder\n"
	.string "there. Every evening Crag puts it back.\l"
	.string "This is training!$"

SevenIsland_Gym_1F_Text_BrannocDefeat::
# 54 "data/maps/SevenIsland_Gym_1F/scripts.pory"
	.string "Moved, at last!$"
