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
	goto_if_set FLAG_IS_CHAMPION, MoongroveCity_Gym_EventScript_Leader_3
MoongroveCity_Gym_EventScript_Leader_1:
# 24 "data/maps/MoongroveCity_Gym/scripts.pory"
	trainerbattle_double TRAINER_LEADER_TORK, MoongroveCity_Gym_Text_Intro, MoongroveCity_Gym_Text_Defeat, MoongroveCity_Gym_Text_NotEnough, MoongroveCity_Gym_EventScript_Defeated, NO_MUSIC
# 25 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_Text_Post, MSGBOX_AUTOCLOSE
	return

MoongroveCity_Gym_EventScript_Leader_2:
# 22 "data/maps/MoongroveCity_Gym/scripts.pory"
	goto MoongroveCity_Gym_EventScript_Rematch
	goto MoongroveCity_Gym_EventScript_Leader_1

MoongroveCity_Gym_EventScript_Leader_3:
# 21 "data/maps/MoongroveCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, MoongroveCity_Gym_EventScript_Leader_2
	goto MoongroveCity_Gym_EventScript_Leader_1


MoongroveCity_Gym_EventScript_Defeated::
# 29 "data/maps/MoongroveCity_Gym/scripts.pory"
	setflag FLAG_BADGE04_GET
# 30 "data/maps/MoongroveCity_Gym/scripts.pory"
	setvar VAR_0x8008, 4
# 31 "data/maps/MoongroveCity_Gym/scripts.pory"
	call Common_EventScript_SetGymTrainers
# 32 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_EventScript_Defeated_Text_0
# 33 "data/maps/MoongroveCity_Gym/scripts.pory"
	setvar VAR_0x8004, 1
# 34 "data/maps/MoongroveCity_Gym/scripts.pory"
	call Common_EventScript_StampPermit
# 35 "data/maps/MoongroveCity_Gym/scripts.pory"
	release
	return


MoongroveCity_Gym_EventScript_Guide::
# 39 "data/maps/MoongroveCity_Gym/scripts.pory"
	lock
# 40 "data/maps/MoongroveCity_Gym/scripts.pory"
	faceplayer
# 41 "data/maps/MoongroveCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, MoongroveCity_Gym_EventScript_Guide_2
# 44 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_EventScript_Guide_Text_1
MoongroveCity_Gym_EventScript_Guide_1:
# 46 "data/maps/MoongroveCity_Gym/scripts.pory"
	release
	return

MoongroveCity_Gym_EventScript_Guide_2:
# 42 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_EventScript_Guide_Text_0
	goto MoongroveCity_Gym_EventScript_Guide_1


MoongroveCity_Gym_EventScript_Statue::
# 50 "data/maps/MoongroveCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE04_GET, MoongroveCity_Gym_EventScript_Statue_1
# 53 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

MoongroveCity_Gym_EventScript_Statue_1:
# 51 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


MoongroveCity_Gym_EventScript_Aziz::
# 58 "data/maps/MoongroveCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_AZIZ, MoongroveCity_Gym_Text_AzizIntro, MoongroveCity_Gym_Text_AzizDefeat
# 59 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_Text_AzizPost, MSGBOX_AUTOCLOSE
	end


MoongroveCity_Gym_EventScript_BoonKeng::
# 64 "data/maps/MoongroveCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_BOON_KENG, MoongroveCity_Gym_Text_BoonKengIntro, MoongroveCity_Gym_Text_BoonKengDefeat
# 65 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_Text_BoonKengPost, MSGBOX_AUTOCLOSE
	end


MoongroveCity_Gym_EventScript_Damini::
# 70 "data/maps/MoongroveCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_DAMINI, MoongroveCity_Gym_Text_DaminiIntro, MoongroveCity_Gym_Text_DaminiDefeat
# 71 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_Text_DaminiPost, MSGBOX_AUTOCLOSE
	end


MoongroveCity_Gym_EventScript_JunHao::
# 76 "data/maps/MoongroveCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_JUN_HAO, MoongroveCity_Gym_Text_JunHaoIntro, MoongroveCity_Gym_Text_JunHaoDefeat
# 77 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_Text_JunHaoPost, MSGBOX_AUTOCLOSE
	end


MoongroveCity_Gym_EventScript_Rematch::
# 148 "data/maps/MoongroveCity_Gym/scripts.pory"
	lock
# 149 "data/maps/MoongroveCity_Gym/scripts.pory"
	faceplayer
# 150 "data/maps/MoongroveCity_Gym/scripts.pory"
	goto_if_set FLAG_DAILY_REMATCH_TORK, MoongroveCity_Gym_EventScript_Rematch_2
# 155 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_EventScript_Rematch_Text_1, MSGBOX_YESNO
# 156 "data/maps/MoongroveCity_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq MoongroveCity_Gym_EventScript_Rematch_5
# 161 "data/maps/MoongroveCity_Gym/scripts.pory"
	closemessage
# 162 "data/maps/MoongroveCity_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_TORK_2, MoongroveCity_Gym_Text_RematchDefeat
# 163 "data/maps/MoongroveCity_Gym/scripts.pory"
	setflag FLAG_DAILY_REMATCH_TORK
# 164 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_EventScript_Rematch_Text_3
# 165 "data/maps/MoongroveCity_Gym/scripts.pory"
	release
	end

MoongroveCity_Gym_EventScript_Rematch_2:
# 151 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_EventScript_Rematch_Text_0
# 152 "data/maps/MoongroveCity_Gym/scripts.pory"
	release
	end

MoongroveCity_Gym_EventScript_Rematch_5:
# 157 "data/maps/MoongroveCity_Gym/scripts.pory"
	msgbox MoongroveCity_Gym_EventScript_Rematch_Text_2
# 158 "data/maps/MoongroveCity_Gym/scripts.pory"
	release
	end


MoongroveCity_Gym_EventScript_Boat_Text_0:
# 11 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "A little wooden rowboat, tied up and\n"
	.string "ready to go.\p"
	.string "Get in?$"

MoongroveCity_Gym_EventScript_Defeated_Text_0:
# 32 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "{PLAYER} received the Tectonic\n"
	.string "Badge!$"

MoongroveCity_Gym_EventScript_Guide_Text_0:
# 42 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "You got across and beat Tork! Not many\n"
	.string "can say that, fog and all.$"

MoongroveCity_Gym_EventScript_Guide_Text_1:
# 44 "data/maps/MoongroveCity_Gym/scripts.pory"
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
# 51 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Moongrove City Pokémon Gym\p"
	.string "Tork's certified Trainers:\n"
	.string "{PLAYER}$"

MoongroveCity_Gym_EventScript_Statue_Text_1:
# 53 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Moongrove City Pokémon Gym\p"
	.string "Tork's certified Trainers:\n"
	.string "None yet.$"

MoongroveCity_Gym_EventScript_Rematch_Text_0:
# 151 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "I've fished enough for one day. The\n"
	.string "tide's out. Tomorrow.$"

MoongroveCity_Gym_EventScript_Rematch_Text_1:
# 155 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Tork: Back for another cast? My\n"
	.string "Pokémon have been biting all week. Fish\l"
	.string "in pairs again?$"

MoongroveCity_Gym_EventScript_Rematch_Text_2:
# 157 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Patience. The fish aren't going\n"
	.string "anywhere.$"

MoongroveCity_Gym_EventScript_Rematch_Text_3:
# 164 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Come back tomorrow. The tide'll be\n"
	.string "different.$"

MoongroveCity_Gym_Text_Intro::
# 81 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Tork: I was up before dawn hunting\n"
	.string "catfish in the mudflats. You'll find my\l"
	.string "Pokémon just as slippery!\p"
	.string "And out here, we fish in pairs.$"

MoongroveCity_Gym_Text_Defeat::
# 85 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Well, I'll be. The big one got away again.$"

MoongroveCity_Gym_Text_NotEnough::
# 89 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Tork: You rowed all this way with one\n"
	.string "Pokémon fit to battle? I fight with two\l"
	.string "at a time.\p"
	.string "Rest up and come back. The tide will\n"
	.string "still be here.$"

MoongroveCity_Gym_Text_Post::
# 93 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Tork: Patience, that's the secret. In\n"
	.string "fishing and in battle.$"

MoongroveCity_Gym_Text_AzizIntro::
# 97 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Shh! You'll scare the fish. Oh, never\n"
	.string "mind. Now you have to battle me.$"

MoongroveCity_Gym_Text_AzizDefeat::
# 101 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "And there goes my catch!$"

MoongroveCity_Gym_Text_AzizPost::
# 105 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "The current past here only runs one\n"
	.string "way. Make sure you're happy with where\l"
	.string "it goes.$"

MoongroveCity_Gym_Text_BoonKengIntro::
# 109 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "I took a wrong turn an hour ago. You\n"
	.string "too? Let's make the most of it!$"

MoongroveCity_Gym_Text_BoonKengDefeat::
# 113 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Lost the way, lost the battle.$"

MoongroveCity_Gym_Text_BoonKengPost::
# 117 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "This arm doesn't reach Tork, I'm sure of\n"
	.string "that now. Give me a mountain path any\l"
	.string "day.$"

MoongroveCity_Gym_Text_DaminiIntro::
# 121 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "I keep watch over these mangroves.\n"
	.string "Let's see if you can handle yourself\l"
	.string "out here.$"

MoongroveCity_Gym_Text_DaminiDefeat::
# 125 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "You can look after yourself, no doubt\n"
	.string "about it.$"

MoongroveCity_Gym_Text_DaminiPost::
# 129 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "The roots hold the mud, and the mud\n"
	.string "holds the island. Mind your oars around\l"
	.string "them.$"

MoongroveCity_Gym_Text_JunHaoIntro::
# 133 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Whoa, somebody made it this far! I\n"
	.string "thought the fog would stop you.$"

MoongroveCity_Gym_Text_JunHaoDefeat::
# 137 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Capsized!$"

MoongroveCity_Gym_Text_JunHaoPost::
# 141 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Tork's deck is just over there. He's\n"
	.string "been sitting so still I thought he was a\l"
	.string "statue.$"

MoongroveCity_Gym_Text_RematchDefeat::
# 169 "data/maps/MoongroveCity_Gym/scripts.pory"
	.string "Got away from me again. The big ones\n"
	.string "always do.$"
