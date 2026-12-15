CorralCity_Gym_MapScripts::
	.byte 0


CorralCity_Gym_EventScript_Marina::
# 9 "data/maps/CorralCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_LEADER_MARINA, CorralCity_Gym_Text_MarinaIntro, CorralCity_Gym_Text_MarinaDefeat, CorralCity_Gym_EventScript_Defeated, NO_MUSIC
# 10 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_Text_MarinaPost, MSGBOX_AUTOCLOSE
	return


CorralCity_Gym_EventScript_Defeated::
# 14 "data/maps/CorralCity_Gym/scripts.pory"
	setflag FLAG_BADGE06_GET
# 15 "data/maps/CorralCity_Gym/scripts.pory"
	settrainerflag TRAINER_AISYAH
# 16 "data/maps/CorralCity_Gym/scripts.pory"
	settrainerflag TRAINER_WEI_LUN
# 17 "data/maps/CorralCity_Gym/scripts.pory"
	settrainerflag TRAINER_KAVITHA
# 18 "data/maps/CorralCity_Gym/scripts.pory"
	settrainerflag TRAINER_ZHI_HAO
# 19 "data/maps/CorralCity_Gym/scripts.pory"
	settrainerflag TRAINER_NURIN
# 20 "data/maps/CorralCity_Gym/scripts.pory"
	settrainerflag TRAINER_HAZIQ
# 21 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Defeated_Text_0
# 22 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_Text_MarinaPost
# 23 "data/maps/CorralCity_Gym/scripts.pory"
	release
	return


CorralCity_Gym_EventScript_Guide::
# 27 "data/maps/CorralCity_Gym/scripts.pory"
	lock
# 28 "data/maps/CorralCity_Gym/scripts.pory"
	faceplayer
# 29 "data/maps/CorralCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, CorralCity_Gym_EventScript_Guide_2
# 34 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Guide_Text_1
# 35 "data/maps/CorralCity_Gym/scripts.pory"
	checkfieldmove FIELD_MOVE_SURF
# 36 "data/maps/CorralCity_Gym/scripts.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq CorralCity_Gym_EventScript_Guide_5
CorralCity_Gym_EventScript_Guide_4:
# 39 "data/maps/CorralCity_Gym/scripts.pory"
	checkfieldmove FIELD_MOVE_DIVE
# 40 "data/maps/CorralCity_Gym/scripts.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq CorralCity_Gym_EventScript_Guide_8
CorralCity_Gym_EventScript_Guide_7:
# 43 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Guide_Text_2
# 44 "data/maps/CorralCity_Gym/scripts.pory"
	release
	return

CorralCity_Gym_EventScript_Guide_2:
# 30 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Guide_Text_0
# 31 "data/maps/CorralCity_Gym/scripts.pory"
	release
	end

CorralCity_Gym_EventScript_Guide_5:
# 37 "data/maps/CorralCity_Gym/scripts.pory"
	goto CorralCity_Gym_EventScript_GuideNotReady
	goto CorralCity_Gym_EventScript_Guide_4

CorralCity_Gym_EventScript_Guide_8:
# 41 "data/maps/CorralCity_Gym/scripts.pory"
	goto CorralCity_Gym_EventScript_GuideNotReady
	goto CorralCity_Gym_EventScript_Guide_7


CorralCity_Gym_EventScript_GuideNotReady::
# 48 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_GuideNotReady_Text_0
# 49 "data/maps/CorralCity_Gym/scripts.pory"
	release
	end


CorralCity_Gym_EventScript_Intercom::
# 54 "data/maps/CorralCity_Gym/scripts.pory"
	lockall
# 55 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Intercom_Text_0, MSGBOX_YESNO
# 56 "data/maps/CorralCity_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq CorralCity_Gym_EventScript_Intercom_2
# 61 "data/maps/CorralCity_Gym/scripts.pory"
	closemessage
# 62 "data/maps/CorralCity_Gym/scripts.pory"
	warp MAP_CORRAL_CITY_GYM, 16, 41
# 63 "data/maps/CorralCity_Gym/scripts.pory"
	waitstate
# 64 "data/maps/CorralCity_Gym/scripts.pory"
	releaseall
	end

CorralCity_Gym_EventScript_Intercom_2:
# 57 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Intercom_Text_1
# 58 "data/maps/CorralCity_Gym/scripts.pory"
	releaseall
	end


CorralCity_Gym_EventScript_Statue::
# 69 "data/maps/CorralCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, CorralCity_Gym_EventScript_Statue_1
# 72 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

CorralCity_Gym_EventScript_Statue_1:
# 70 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


CorralCity_Gym_EventScript_Defeated_Text_0:
# 21 "data/maps/CorralCity_Gym/scripts.pory"
	.string "{PLAYER} received the Marina Gym\n"
	.string "Badge!\p"
	.string "(Placeholder Gym: the badge flag is\n"
	.string "set.)$"

CorralCity_Gym_EventScript_Guide_Text_0:
# 30 "data/maps/CorralCity_Gym/scripts.pory"
	.string "You swam all that in the dark and still\n"
	.string "beat Marina? You're part Wailmer!$"

CorralCity_Gym_EventScript_Guide_Text_1:
# 34 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Hey, Challenger! Marina's at the far end,\n"
	.string "and the only way there is under the\l"
	.string "floor.\p"
	.string "It's pitch dark down there. So look\n"
	.string "through the glass first! Learn the way,\l"
	.string "then dive and swim it from memory.\p"
	.string "See a shadow? That's one of our divers,\n"
	.string "waiting down a wrong turning.\p"
	.string "Every room's closed off, and not every\n"
	.string "pool leads on. If you're lost, call me on\l"
	.string "the intercom.$"

CorralCity_Gym_EventScript_Guide_Text_2:
# 43 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Marina uses Water types. Electric and\n"
	.string "Grass moves are your best bet!$"

CorralCity_Gym_EventScript_GuideNotReady_Text_0:
# 48 "data/maps/CorralCity_Gym/scripts.pory"
	.string "You'll need both Surf and Dive on your\n"
	.string "team, though. Come back when you've got\l"
	.string "them!$"

CorralCity_Gym_EventScript_Intercom_Text_0:
# 55 "data/maps/CorralCity_Gym/scripts.pory"
	.string "It's an intercom to the lobby.\p"
	.string "Guide: Need a way out? I can bring you\n"
	.string "back to the front door.$"

CorralCity_Gym_EventScript_Intercom_Text_1:
# 57 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Guide: Right you are. Mind the dark!$"

CorralCity_Gym_EventScript_Statue_Text_0:
# 70 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Corral City Pokémon Gym\p"
	.string "Marina's certified Trainers:\n"
	.string "{PLAYER}$"

CorralCity_Gym_EventScript_Statue_Text_1:
# 72 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Corral City Pokémon Gym\p"
	.string "Marina's certified Trainers:\n"
	.string "None yet.$"

CorralCity_Gym_Text_MarinaIntro::
# 76 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Marina: You found your way in the dark.\n"
	.string "Most people come up in the wrong room\l"
	.string "and give up.\p"
	.string "I've swum every current around\n"
	.string "Pokétopia. Let's see if you can keep\l"
	.string "your head above water!$"

CorralCity_Gym_Text_MarinaDefeat::
# 80 "data/maps/CorralCity_Gym/scripts.pory"
	.string "You read the tide better than I did\n"
	.string "today.$"

CorralCity_Gym_Text_MarinaPost::
# 84 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Marina: The sea always gives back what\n"
	.string "you put into it.\p"
	.string "No need to swim home. Use the intercom\n"
	.string "on the wall, and you'll be back at the\l"
	.string "door.$"
