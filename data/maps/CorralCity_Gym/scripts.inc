CorralCity_Gym_MapScripts::
	.byte 0


CorralCity_Gym_EventScript_Marina::
# 9 "data/maps/CorralCity_Gym/scripts.pory"
	goto_if_set FLAG_IS_CHAMPION, CorralCity_Gym_EventScript_Marina_3
CorralCity_Gym_EventScript_Marina_1:
# 12 "data/maps/CorralCity_Gym/scripts.pory"
	trainerbattle_single TRAINER_LEADER_MARINA, CorralCity_Gym_Text_MarinaIntro, CorralCity_Gym_Text_MarinaDefeat, CorralCity_Gym_EventScript_Defeated, NO_MUSIC
# 13 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_Text_MarinaPost, MSGBOX_AUTOCLOSE
	return

CorralCity_Gym_EventScript_Marina_2:
# 10 "data/maps/CorralCity_Gym/scripts.pory"
	goto CorralCity_Gym_EventScript_Rematch
	goto CorralCity_Gym_EventScript_Marina_1

CorralCity_Gym_EventScript_Marina_3:
# 9 "data/maps/CorralCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, CorralCity_Gym_EventScript_Marina_2
	goto CorralCity_Gym_EventScript_Marina_1


CorralCity_Gym_EventScript_Defeated::
# 17 "data/maps/CorralCity_Gym/scripts.pory"
	setflag FLAG_BADGE06_GET
# 18 "data/maps/CorralCity_Gym/scripts.pory"
	settrainerflag TRAINER_AISYAH
# 19 "data/maps/CorralCity_Gym/scripts.pory"
	settrainerflag TRAINER_WEI_LUN
# 20 "data/maps/CorralCity_Gym/scripts.pory"
	settrainerflag TRAINER_KAVITHA
# 21 "data/maps/CorralCity_Gym/scripts.pory"
	settrainerflag TRAINER_ZHI_HAO
# 22 "data/maps/CorralCity_Gym/scripts.pory"
	settrainerflag TRAINER_NURIN
# 23 "data/maps/CorralCity_Gym/scripts.pory"
	settrainerflag TRAINER_HAZIQ
# 24 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Defeated_Text_0
# 25 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_Text_MarinaPost
# 26 "data/maps/CorralCity_Gym/scripts.pory"
	release
	return


CorralCity_Gym_EventScript_Guide::
# 30 "data/maps/CorralCity_Gym/scripts.pory"
	lock
# 31 "data/maps/CorralCity_Gym/scripts.pory"
	faceplayer
# 32 "data/maps/CorralCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, CorralCity_Gym_EventScript_Guide_2
# 37 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Guide_Text_1
# 38 "data/maps/CorralCity_Gym/scripts.pory"
	checkfieldmove FIELD_MOVE_SURF
# 39 "data/maps/CorralCity_Gym/scripts.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq CorralCity_Gym_EventScript_Guide_5
CorralCity_Gym_EventScript_Guide_4:
# 42 "data/maps/CorralCity_Gym/scripts.pory"
	checkfieldmove FIELD_MOVE_DIVE
# 43 "data/maps/CorralCity_Gym/scripts.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq CorralCity_Gym_EventScript_Guide_8
CorralCity_Gym_EventScript_Guide_7:
# 46 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Guide_Text_2
# 47 "data/maps/CorralCity_Gym/scripts.pory"
	release
	return

CorralCity_Gym_EventScript_Guide_2:
# 33 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Guide_Text_0
# 34 "data/maps/CorralCity_Gym/scripts.pory"
	release
	end

CorralCity_Gym_EventScript_Guide_5:
# 40 "data/maps/CorralCity_Gym/scripts.pory"
	goto CorralCity_Gym_EventScript_GuideNotReady
	goto CorralCity_Gym_EventScript_Guide_4

CorralCity_Gym_EventScript_Guide_8:
# 44 "data/maps/CorralCity_Gym/scripts.pory"
	goto CorralCity_Gym_EventScript_GuideNotReady
	goto CorralCity_Gym_EventScript_Guide_7


CorralCity_Gym_EventScript_GuideNotReady::
# 51 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_GuideNotReady_Text_0
# 52 "data/maps/CorralCity_Gym/scripts.pory"
	release
	end


CorralCity_Gym_EventScript_Intercom::
# 57 "data/maps/CorralCity_Gym/scripts.pory"
	lockall
# 58 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Intercom_Text_0, MSGBOX_YESNO
# 59 "data/maps/CorralCity_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq CorralCity_Gym_EventScript_Intercom_2
# 64 "data/maps/CorralCity_Gym/scripts.pory"
	closemessage
# 65 "data/maps/CorralCity_Gym/scripts.pory"
	warp MAP_CORRAL_CITY_GYM, 16, 41
# 66 "data/maps/CorralCity_Gym/scripts.pory"
	waitstate
# 67 "data/maps/CorralCity_Gym/scripts.pory"
	releaseall
	end

CorralCity_Gym_EventScript_Intercom_2:
# 60 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Intercom_Text_1
# 61 "data/maps/CorralCity_Gym/scripts.pory"
	releaseall
	end


CorralCity_Gym_EventScript_Statue::
# 72 "data/maps/CorralCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, CorralCity_Gym_EventScript_Statue_1
# 75 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

CorralCity_Gym_EventScript_Statue_1:
# 73 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


CorralCity_Gym_EventScript_Rematch::
# 94 "data/maps/CorralCity_Gym/scripts.pory"
	lock
# 95 "data/maps/CorralCity_Gym/scripts.pory"
	faceplayer
# 96 "data/maps/CorralCity_Gym/scripts.pory"
	goto_if_set FLAG_DAILY_REMATCH_MARINA, CorralCity_Gym_EventScript_Rematch_2
# 101 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Rematch_Text_1, MSGBOX_YESNO
# 102 "data/maps/CorralCity_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq CorralCity_Gym_EventScript_Rematch_5
# 107 "data/maps/CorralCity_Gym/scripts.pory"
	closemessage
# 108 "data/maps/CorralCity_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_MARINA_2, CorralCity_Gym_Text_RematchDefeat
# 109 "data/maps/CorralCity_Gym/scripts.pory"
	setflag FLAG_DAILY_REMATCH_MARINA
# 110 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Rematch_Text_3
# 111 "data/maps/CorralCity_Gym/scripts.pory"
	release
	end

CorralCity_Gym_EventScript_Rematch_2:
# 97 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Rematch_Text_0
# 98 "data/maps/CorralCity_Gym/scripts.pory"
	release
	end

CorralCity_Gym_EventScript_Rematch_5:
# 103 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Rematch_Text_2
# 104 "data/maps/CorralCity_Gym/scripts.pory"
	release
	end


CorralCity_Gym_EventScript_Defeated_Text_0:
# 24 "data/maps/CorralCity_Gym/scripts.pory"
	.string "{PLAYER} received the Pearl Badge!$"

CorralCity_Gym_EventScript_Guide_Text_0:
# 33 "data/maps/CorralCity_Gym/scripts.pory"
	.string "You swam all that in the dark and still\n"
	.string "beat Marina? You're part Wailmer!$"

CorralCity_Gym_EventScript_Guide_Text_1:
# 37 "data/maps/CorralCity_Gym/scripts.pory"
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
# 46 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Marina uses Water types. Electric and\n"
	.string "Grass moves are your best bet!$"

CorralCity_Gym_EventScript_GuideNotReady_Text_0:
# 51 "data/maps/CorralCity_Gym/scripts.pory"
	.string "You'll need both Surf and Dive on your\n"
	.string "team, though. Come back when you've got\l"
	.string "them!$"

CorralCity_Gym_EventScript_Intercom_Text_0:
# 58 "data/maps/CorralCity_Gym/scripts.pory"
	.string "It's an intercom to the lobby.\p"
	.string "Guide: Need a way out? I can bring you\n"
	.string "back to the front door.$"

CorralCity_Gym_EventScript_Intercom_Text_1:
# 60 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Guide: Right you are. Mind the dark!$"

CorralCity_Gym_EventScript_Statue_Text_0:
# 73 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Corral City Pokémon Gym\p"
	.string "Marina's certified Trainers:\n"
	.string "{PLAYER}$"

CorralCity_Gym_EventScript_Statue_Text_1:
# 75 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Corral City Pokémon Gym\p"
	.string "Marina's certified Trainers:\n"
	.string "None yet.$"

CorralCity_Gym_EventScript_Rematch_Text_0:
# 97 "data/maps/CorralCity_Gym/scripts.pory"
	.string "We've been under once today. Tomorrow,\n"
	.string "when the water's clear.$"

CorralCity_Gym_EventScript_Rematch_Text_1:
# 101 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Marina: The Champion, back in the deep\n"
	.string "end! The current's strong today. Dive in\l"
	.string "again?$"

CorralCity_Gym_EventScript_Rematch_Text_2:
# 103 "data/maps/CorralCity_Gym/scripts.pory"
	.string "The sea will still be here.$"

CorralCity_Gym_EventScript_Rematch_Text_3:
# 110 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Come back tomorrow. It's a different\n"
	.string "sea every day.$"

CorralCity_Gym_Text_MarinaIntro::
# 79 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Marina: You found your way in the dark.\n"
	.string "Most people come up in the wrong room\l"
	.string "and give up.\p"
	.string "I've swum every current around\n"
	.string "Pokétopia. Let's see if you can keep\l"
	.string "your head above water!$"

CorralCity_Gym_Text_MarinaDefeat::
# 83 "data/maps/CorralCity_Gym/scripts.pory"
	.string "You read the tide better than I did\n"
	.string "today.$"

CorralCity_Gym_Text_MarinaPost::
# 87 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Marina: The sea always gives back what\n"
	.string "you put into it.\p"
	.string "No need to swim home. Use the intercom\n"
	.string "on the wall, and you'll be back at the\l"
	.string "door.$"

CorralCity_Gym_Text_RematchDefeat::
# 115 "data/maps/CorralCity_Gym/scripts.pory"
	.string "You read the tide again. I'll have to\n"
	.string "swim further out.$"
