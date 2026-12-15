MoongroveCity_Gym_MapScripts::
	.byte 0


MoongroveCity_Gym_EventScript_Boat::
# 10 "data/maps/MoongroveCity_Gym/scripts.pory"
	lockall
# 11 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_EventScript_Boat_Text_0, MSGBOX_YESNO
# 12 "data/maps/MoongroveCity_Gym/scripts.pory"
	closemessage
# 13 "data/maps/MoongroveCity_Gym/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq MoongroveCity_Gym_EventScript_Boat_2
MoongroveCity_Gym_EventScript_Boat_1:
# 17 "data/maps/MoongroveCity_Gym/scripts.pory"
	releaseall
	return

MoongroveCity_Gym_EventScript_Boat_2:
# 14 "data/maps/MoongroveCity_Gym/scripts.pory"
	dofieldeffect FLDEFF_USE_SURF
# 15 "data/maps/MoongroveCity_Gym/scripts.pory"
	waitfieldeffect FLDEFF_USE_SURF
	goto MoongroveCity_Gym_EventScript_Boat_1


MoongroveCity_Gym_EventScript_Leader::
# 21 "data/maps/MoongroveCity_Gym/scripts.pory"
	trainerbattle_double TRAINER_LEADER_TORK, MoongroveCity_Gym_Text_Intro, MoongroveCity_Gym_Text_Defeat, MoongroveCity_Gym_Text_NotEnough, MoongroveCity_Gym_EventScript_Defeated, NO_MUSIC
# 22 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_Text_Post, MSGBOX_AUTOCLOSE
	return


MoongroveCity_Gym_EventScript_Defeated::
# 26 "data/maps/MoongroveCity_Gym/scripts.pory"
	setflag FLAG_BADGE04_GET
# 27 "data/maps/MoongroveCity_Gym/scripts.pory"
	setvar VAR_0x8008, 4
# 28 "data/maps/MoongroveCity_Gym/scripts.pory"
	call Common_EventScript_SetGymTrainers
# 29 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_EventScript_Defeated_Text_0
# 30 "data/maps/MoongroveCity_Gym/scripts.pory"
	release
	return


MoongroveCity_Gym_EventScript_Guide::
# 34 "data/maps/MoongroveCity_Gym/scripts.pory"
	lock
# 35 "data/maps/MoongroveCity_Gym/scripts.pory"
	faceplayer
# 36 "data/maps/MoongroveCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, MoongroveCity_Gym_EventScript_Guide_2
# 39 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_EventScript_Guide_Text_1
MoongroveCity_Gym_EventScript_Guide_1:
# 41 "data/maps/MoongroveCity_Gym/scripts.pory"
	release
	return

MoongroveCity_Gym_EventScript_Guide_2:
# 37 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_EventScript_Guide_Text_0
	goto MoongroveCity_Gym_EventScript_Guide_1


MoongroveCity_Gym_EventScript_Statue::
# 45 "data/maps/MoongroveCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, MoongroveCity_Gym_EventScript_Statue_1
# 48 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

MoongroveCity_Gym_EventScript_Statue_1:
# 46 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


MoongroveCity_Gym_EventScript_Aziz::
# 53 "data/maps/MoongroveCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_AZIZ, MoongroveCity_Gym_Text_AzizIntro, MoongroveCity_Gym_Text_AzizDefeat
# 54 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_Text_AzizPost, MSGBOX_AUTOCLOSE
	end


MoongroveCity_Gym_EventScript_BoonKeng::
# 59 "data/maps/MoongroveCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_BOON_KENG, MoongroveCity_Gym_Text_BoonKengIntro, MoongroveCity_Gym_Text_BoonKengDefeat
# 60 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_Text_BoonKengPost, MSGBOX_AUTOCLOSE
	end


MoongroveCity_Gym_EventScript_Damini::
# 65 "data/maps/MoongroveCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_DAMINI, MoongroveCity_Gym_Text_DaminiIntro, MoongroveCity_Gym_Text_DaminiDefeat
# 66 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_Text_DaminiPost, MSGBOX_AUTOCLOSE
	end


MoongroveCity_Gym_EventScript_JunHao::
# 71 "data/maps/MoongroveCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_JUN_HAO, MoongroveCity_Gym_Text_JunHaoIntro, MoongroveCity_Gym_Text_JunHaoDefeat
# 72 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_Text_JunHaoPost, MSGBOX_AUTOCLOSE
	end


MoongroveCity_Gym_EventScript_Boat_Text_0:
# 11 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "A little wooden rowboat, tied up and\n"
	.string "ready to go.\p"
	.string "Get in?$"

MoongroveCity_Gym_EventScript_Defeated_Text_0:
# 29 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "{PLAYER} received the Tork Gym\n"
	.string "Badge!\p"
	.string "(Placeholder Gym: the badge flag is\n"
	.string "set.)$"

MoongroveCity_Gym_EventScript_Guide_Text_0:
# 37 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "You got across and beat Tork! Not many\n"
	.string "can say that, fog and all.$"

MoongroveCity_Gym_EventScript_Guide_Text_1:
# 39 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Hey, Challenger! Tork's on the far side\n"
	.string "of the mangroves, and the only way over\l"
	.string "is by rowboat.\p"
	.string "Watch the dark, rippling water. The\n"
	.string "current's too strong to row against, so\l"
	.string "it'll carry you along whether you like it\l"
	.string "or not.\p"
	.string "Tork uses Ground-type Pokémon, two at\n"
	.string "a time. Grass-type moves will serve you\l"
	.string "well, but bring at least two Pokémon\l"
	.string "that can battle!$"

MoongroveCity_Gym_EventScript_Statue_Text_0:
# 46 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Moongrove City Pokémon Gym\p"
	.string "Tork's certified Trainers:\n"
	.string "{PLAYER}$"

MoongroveCity_Gym_EventScript_Statue_Text_1:
# 48 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Moongrove City Pokémon Gym\p"
	.string "Tork's certified Trainers:\n"
	.string "None yet.$"

MoongroveCity_Gym_Text_Intro::
# 76 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Tork: I was up before dawn hunting\n"
	.string "catfish in the mudflats. You'll find my\l"
	.string "Pokémon just as slippery!\p"
	.string "And out here, we fish in pairs.$"

MoongroveCity_Gym_Text_Defeat::
# 80 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Well, I'll be. The big one got away again.$"

MoongroveCity_Gym_Text_NotEnough::
# 84 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Tork: You rowed all this way with one\n"
	.string "Pokémon fit to battle? I fight with two\l"
	.string "at a time.\p"
	.string "Rest up and come back. The tide will\n"
	.string "still be here.$"

MoongroveCity_Gym_Text_Post::
# 88 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Tork: Patience, that's the secret. In\n"
	.string "fishing and in battle.$"

MoongroveCity_Gym_Text_AzizIntro::
# 92 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Shh! You'll scare the fish. Oh, never\n"
	.string "mind. Now you have to battle me.$"

MoongroveCity_Gym_Text_AzizDefeat::
# 96 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "And there goes my catch!$"

MoongroveCity_Gym_Text_AzizPost::
# 100 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "The current past here only runs one\n"
	.string "way. Make sure you're happy with where\l"
	.string "it goes.$"

MoongroveCity_Gym_Text_BoonKengIntro::
# 104 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "I took a wrong turn an hour ago. You\n"
	.string "too? Let's make the most of it!$"

MoongroveCity_Gym_Text_BoonKengDefeat::
# 108 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Lost the way, lost the battle.$"

MoongroveCity_Gym_Text_BoonKengPost::
# 112 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "This arm doesn't reach Tork, I'm sure of\n"
	.string "that now. Give me a mountain path any\l"
	.string "day.$"

MoongroveCity_Gym_Text_DaminiIntro::
# 116 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "I keep watch over these mangroves.\n"
	.string "Let's see if you can handle yourself\l"
	.string "out here.$"

MoongroveCity_Gym_Text_DaminiDefeat::
# 120 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "You can look after yourself, no doubt\n"
	.string "about it.$"

MoongroveCity_Gym_Text_DaminiPost::
# 124 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "The roots hold the mud, and the mud\n"
	.string "holds the island. Mind your oars around\l"
	.string "them.$"

MoongroveCity_Gym_Text_JunHaoIntro::
# 128 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Whoa, somebody made it this far! I\n"
	.string "thought the fog would stop you.$"

MoongroveCity_Gym_Text_JunHaoDefeat::
# 132 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Capsized!$"

MoongroveCity_Gym_Text_JunHaoPost::
# 136 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Tork's deck is just over there. He's\n"
	.string "been sitting so still I thought he was a\l"
	.string "statue.$"
