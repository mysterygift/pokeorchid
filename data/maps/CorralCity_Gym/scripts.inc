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
	setvar VAR_0x8004, 3
# 26 "data/maps/CorralCity_Gym/scripts.pory"
	call Common_EventScript_StampPermit
# 27 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_Text_MarinaPost
# 28 "data/maps/CorralCity_Gym/scripts.pory"
	release
	return


CorralCity_Gym_EventScript_Guide::
# 32 "data/maps/CorralCity_Gym/scripts.pory"
	lock
# 33 "data/maps/CorralCity_Gym/scripts.pory"
	faceplayer
# 34 "data/maps/CorralCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, CorralCity_Gym_EventScript_Guide_2
# 39 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Guide_Text_1
# 40 "data/maps/CorralCity_Gym/scripts.pory"
	goto_if_unset FLAG_BADGE05_GET, CorralCity_Gym_EventScript_Guide_5
# 45 "data/maps/CorralCity_Gym/scripts.pory"
	checkfieldmove FIELD_MOVE_SURF
# 46 "data/maps/CorralCity_Gym/scripts.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq CorralCity_Gym_EventScript_Guide_8
CorralCity_Gym_EventScript_Guide_7:
# 49 "data/maps/CorralCity_Gym/scripts.pory"
	checkfieldmove FIELD_MOVE_DIVE
# 50 "data/maps/CorralCity_Gym/scripts.pory"
	compare VAR_RESULT, PARTY_SIZE
	goto_if_eq CorralCity_Gym_EventScript_Guide_11
CorralCity_Gym_EventScript_Guide_10:
# 53 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Guide_Text_3
# 54 "data/maps/CorralCity_Gym/scripts.pory"
	release
	return

CorralCity_Gym_EventScript_Guide_2:
# 35 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Guide_Text_0
# 36 "data/maps/CorralCity_Gym/scripts.pory"
	release
	end

CorralCity_Gym_EventScript_Guide_5:
# 41 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Guide_Text_2
# 42 "data/maps/CorralCity_Gym/scripts.pory"
	release
	end

CorralCity_Gym_EventScript_Guide_8:
# 47 "data/maps/CorralCity_Gym/scripts.pory"
	goto CorralCity_Gym_EventScript_GuideNotReady
	goto CorralCity_Gym_EventScript_Guide_7

CorralCity_Gym_EventScript_Guide_11:
# 51 "data/maps/CorralCity_Gym/scripts.pory"
	goto CorralCity_Gym_EventScript_GuideNotReady
	goto CorralCity_Gym_EventScript_Guide_10


CorralCity_Gym_EventScript_GuideNotReady::
# 58 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_GuideNotReady_Text_0
# 59 "data/maps/CorralCity_Gym/scripts.pory"
	release
	end


CorralCity_Gym_EventScript_Intercom::
# 64 "data/maps/CorralCity_Gym/scripts.pory"
	lockall
# 65 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Intercom_Text_0, MSGBOX_YESNO
# 66 "data/maps/CorralCity_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq CorralCity_Gym_EventScript_Intercom_2
# 71 "data/maps/CorralCity_Gym/scripts.pory"
	closemessage
# 72 "data/maps/CorralCity_Gym/scripts.pory"
	warp MAP_CORRAL_CITY_GYM, 16, 41
# 73 "data/maps/CorralCity_Gym/scripts.pory"
	waitstate
# 74 "data/maps/CorralCity_Gym/scripts.pory"
	releaseall
	end

CorralCity_Gym_EventScript_Intercom_2:
# 67 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Intercom_Text_1
# 68 "data/maps/CorralCity_Gym/scripts.pory"
	releaseall
	end


CorralCity_Gym_EventScript_Statue::
# 79 "data/maps/CorralCity_Gym/scripts.pory"
	goto_if_set FLAG_BADGE06_GET, CorralCity_Gym_EventScript_Statue_1
# 82 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

CorralCity_Gym_EventScript_Statue_1:
# 80 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


CorralCity_Gym_EventScript_Rematch::
# 101 "data/maps/CorralCity_Gym/scripts.pory"
	lock
# 102 "data/maps/CorralCity_Gym/scripts.pory"
	faceplayer
# 103 "data/maps/CorralCity_Gym/scripts.pory"
	goto_if_set FLAG_DAILY_REMATCH_MARINA, CorralCity_Gym_EventScript_Rematch_2
# 108 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Rematch_Text_1, MSGBOX_YESNO
# 109 "data/maps/CorralCity_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq CorralCity_Gym_EventScript_Rematch_5
# 114 "data/maps/CorralCity_Gym/scripts.pory"
	closemessage
# 115 "data/maps/CorralCity_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_MARINA_2, CorralCity_Gym_Text_RematchDefeat
# 116 "data/maps/CorralCity_Gym/scripts.pory"
	setflag FLAG_DAILY_REMATCH_MARINA
# 117 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Rematch_Text_3
# 118 "data/maps/CorralCity_Gym/scripts.pory"
	release
	end

CorralCity_Gym_EventScript_Rematch_2:
# 104 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Rematch_Text_0
# 105 "data/maps/CorralCity_Gym/scripts.pory"
	release
	end

CorralCity_Gym_EventScript_Rematch_5:
# 110 "data/maps/CorralCity_Gym/scripts.pory"
	msgbox CorralCity_Gym_EventScript_Rematch_Text_2
# 111 "data/maps/CorralCity_Gym/scripts.pory"
	release
	end


CorralCity_Gym_EventScript_Defeated_Text_0:
# 24 "data/maps/CorralCity_Gym/scripts.pory"
	.string "{PLAYER} received the Pearl Badge!$"

CorralCity_Gym_EventScript_Guide_Text_0:
# 35 "data/maps/CorralCity_Gym/scripts.pory"
	.string "You swam all that in the dark and still\n"
	.string "beat Marina? You're part Wailmer!$"

CorralCity_Gym_EventScript_Guide_Text_1:
# 39 "data/maps/CorralCity_Gym/scripts.pory"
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
# 41 "data/maps/CorralCity_Gym/scripts.pory"
	.string "You'll need Mo's Badge first, though.\n"
	.string "Nobody Surfs in here until he's\l"
	.string "certified them!$"

CorralCity_Gym_EventScript_Guide_Text_3:
# 53 "data/maps/CorralCity_Gym/scripts.pory"
	.string "In here, the Gym lends you a licence to\n"
	.string "Dive. Out at sea, you'll need Marina's\l"
	.string "Badge.\p"
	.string "Marina uses Water types. Electric and\n"
	.string "Grass moves are your best bet!$"

CorralCity_Gym_EventScript_GuideNotReady_Text_0:
# 58 "data/maps/CorralCity_Gym/scripts.pory"
	.string "You'll need both Surf and Dive on your\n"
	.string "team, though. Come back when you've got\l"
	.string "them!$"

CorralCity_Gym_EventScript_Intercom_Text_0:
# 65 "data/maps/CorralCity_Gym/scripts.pory"
	.string "It's an intercom to the lobby.\p"
	.string "Guide: Need a way out? I can bring you\n"
	.string "back to the front door.$"

CorralCity_Gym_EventScript_Intercom_Text_1:
# 67 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Guide: Right you are. Mind the dark!$"

CorralCity_Gym_EventScript_Statue_Text_0:
# 80 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Corral City Pokémon Gym\p"
	.string "Marina's certified Trainers:\n"
	.string "{PLAYER}$"

CorralCity_Gym_EventScript_Statue_Text_1:
# 82 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Corral City Pokémon Gym\p"
	.string "Marina's certified Trainers:\n"
	.string "None yet.$"

CorralCity_Gym_EventScript_Rematch_Text_0:
# 104 "data/maps/CorralCity_Gym/scripts.pory"
	.string "We've been under once today. Tomorrow,\n"
	.string "when the water's clear.$"

CorralCity_Gym_EventScript_Rematch_Text_1:
# 108 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Marina: The Champion, back in the deep\n"
	.string "end! The current's strong today. Dive in\l"
	.string "again?$"

CorralCity_Gym_EventScript_Rematch_Text_2:
# 110 "data/maps/CorralCity_Gym/scripts.pory"
	.string "The sea will still be here.$"

CorralCity_Gym_EventScript_Rematch_Text_3:
# 117 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Come back tomorrow. It's a different\n"
	.string "sea every day.$"

CorralCity_Gym_Text_MarinaIntro::
# 86 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Marina: You found your way in the dark.\n"
	.string "Most people come up in the wrong room\l"
	.string "and give up.\p"
	.string "I've swum every current around\n"
	.string "Pokétopia. Let's see if you can keep\l"
	.string "your head above water!$"

CorralCity_Gym_Text_MarinaDefeat::
# 90 "data/maps/CorralCity_Gym/scripts.pory"
	.string "You read the tide better than I did\n"
	.string "today.$"

CorralCity_Gym_Text_MarinaPost::
# 94 "data/maps/CorralCity_Gym/scripts.pory"
	.string "Marina: The sea always gives back what\n"
	.string "you put into it.\p"
	.string "No need to swim home. Use the intercom\n"
	.string "on the wall, and you'll be back at the\l"
	.string "door.$"

CorralCity_Gym_Text_RematchDefeat::
# 122 "data/maps/CorralCity_Gym/scripts.pory"
	.string "You read the tide again. I'll have to\n"
	.string "swim further out.$"
