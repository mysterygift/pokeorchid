OneIsland_Gym_MapScripts::
# 14 "data/maps/OneIsland_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, OneIsland_Gym_MapScripts_MAP_SCRIPT_ON_LOAD
	.byte 0

OneIsland_Gym_MapScripts_MAP_SCRIPT_ON_LOAD:
# 15 "data/maps/OneIsland_Gym/scripts.pory"
	callnative SeviiSwitchboard_Draw
	return


OneIsland_Gym_EventScript_Socket::
# 20 "data/maps/OneIsland_Gym/scripts.pory"
	lockall
# 21 "data/maps/OneIsland_Gym/scripts.pory"
	callnative SeviiSwitchboard_Socket
# 22 "data/maps/OneIsland_Gym/scripts.pory"
	switch VAR_RESULT
# 23 "data/maps/OneIsland_Gym/scripts.pory"
	case 0, OneIsland_Gym_EventScript_Socket_3
# 26 "data/maps/OneIsland_Gym/scripts.pory"
	case 1, OneIsland_Gym_EventScript_Socket_4
# 31 "data/maps/OneIsland_Gym/scripts.pory"
	case 2, OneIsland_Gym_EventScript_Socket_5
# 34 "data/maps/OneIsland_Gym/scripts.pory"
	case 3, OneIsland_Gym_EventScript_Socket_6
# 37 "data/maps/OneIsland_Gym/scripts.pory"
	case 4, OneIsland_Gym_EventScript_Socket_7
# 43 "data/maps/OneIsland_Gym/scripts.pory"
	case 5, OneIsland_Gym_EventScript_Socket_8
OneIsland_Gym_EventScript_Socket_1:
# 47 "data/maps/OneIsland_Gym/scripts.pory"
	releaseall
	end

OneIsland_Gym_EventScript_Socket_3:
# 24 "data/maps/OneIsland_Gym/scripts.pory"
	playse SE_CLICK
# 25 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Socket_Text_0
	goto OneIsland_Gym_EventScript_Socket_1

OneIsland_Gym_EventScript_Socket_4:
# 27 "data/maps/OneIsland_Gym/scripts.pory"
	playse SE_SWITCH
# 28 "data/maps/OneIsland_Gym/scripts.pory"
	waitse
# 29 "data/maps/OneIsland_Gym/scripts.pory"
	playse SE_M_THUNDERBOLT2
# 30 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Socket_Text_1
	goto OneIsland_Gym_EventScript_Socket_1

OneIsland_Gym_EventScript_Socket_5:
# 32 "data/maps/OneIsland_Gym/scripts.pory"
	playse SE_CLICK
# 33 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Socket_Text_2
	goto OneIsland_Gym_EventScript_Socket_1

OneIsland_Gym_EventScript_Socket_6:
# 35 "data/maps/OneIsland_Gym/scripts.pory"
	playse SE_FAILURE
# 36 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Socket_Text_3
	goto OneIsland_Gym_EventScript_Socket_1

OneIsland_Gym_EventScript_Socket_7:
# 38 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_SWITCHBOARD_CORD, OneIsland_Gym_EventScript_Socket_9
# 41 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Socket_Text_5
	goto OneIsland_Gym_EventScript_Socket_1

OneIsland_Gym_EventScript_Socket_8:
# 44 "data/maps/OneIsland_Gym/scripts.pory"
	playse SE_CLICK
# 45 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Socket_Text_6
	goto OneIsland_Gym_EventScript_Socket_1

OneIsland_Gym_EventScript_Socket_9:
# 39 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Socket_Text_4
	goto OneIsland_Gym_EventScript_Socket_1


OneIsland_Gym_EventScript_Pad::
# 52 "data/maps/OneIsland_Gym/scripts.pory"
	callnative SeviiSwitchboard_Pad
# 53 "data/maps/OneIsland_Gym/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq OneIsland_Gym_EventScript_Pad_2
OneIsland_Gym_EventScript_Pad_1:
	end

OneIsland_Gym_EventScript_Pad_2:
# 54 "data/maps/OneIsland_Gym/scripts.pory"
	lockall
# 55 "data/maps/OneIsland_Gym/scripts.pory"
	warpteleport MAP_ONE_ISLAND_GYM, VAR_0x8004, VAR_0x8005
# 56 "data/maps/OneIsland_Gym/scripts.pory"
	waitstate
# 57 "data/maps/OneIsland_Gym/scripts.pory"
	releaseall
	goto OneIsland_Gym_EventScript_Pad_1


OneIsland_Gym_EventScript_Guide::
# 63 "data/maps/OneIsland_Gym/scripts.pory"
	lock
# 64 "data/maps/OneIsland_Gym/scripts.pory"
	faceplayer
# 65 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE01_GET, OneIsland_Gym_EventScript_Guide_2
# 68 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Guide_Text_1
OneIsland_Gym_EventScript_Guide_1:
# 70 "data/maps/OneIsland_Gym/scripts.pory"
	release
	end

OneIsland_Gym_EventScript_Guide_2:
# 66 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Guide_Text_0
	goto OneIsland_Gym_EventScript_Guide_1


OneIsland_Gym_EventScript_Statue::
# 75 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE01_GET, OneIsland_Gym_EventScript_Statue_1
# 78 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

OneIsland_Gym_EventScript_Statue_1:
# 76 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


OneIsland_Gym_EventScript_Counter::
# 83 "data/maps/OneIsland_Gym/scripts.pory"
	lockall
# 84 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE01_GET, OneIsland_Gym_EventScript_Counter_2
# 87 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Counter_Text_1
OneIsland_Gym_EventScript_Counter_1:
# 89 "data/maps/OneIsland_Gym/scripts.pory"
	releaseall
	end

OneIsland_Gym_EventScript_Counter_2:
# 85 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Counter_Text_0
	goto OneIsland_Gym_EventScript_Counter_1


OneIsland_Gym_EventScript_Celio::
# 96 "data/maps/OneIsland_Gym/scripts.pory"
	lock
# 97 "data/maps/OneIsland_Gym/scripts.pory"
	faceplayer
# 98 "data/maps/OneIsland_Gym/scripts.pory"
	compare VAR_SEVII_ONE, SEVII_ONE_SPA_ASKED
	goto_if_eq OneIsland_Gym_EventScript_Celio_2
# 109 "data/maps/OneIsland_Gym/scripts.pory"
	compare VAR_SEVII_ONE, SEVII_ONE_SPA_FITTED
	goto_if_eq OneIsland_Gym_EventScript_Celio_5
# 117 "data/maps/OneIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_LEADER_CELIO, OneIsland_Gym_Text_Intro, OneIsland_Gym_Text_Defeat, OneIsland_Gym_EventScript_Defeated, NO_MUSIC
# 118 "data/maps/OneIsland_Gym/scripts.pory"
	compare VAR_SEVII_ONE, SEVII_ONE_SPA_PART
	goto_if_eq OneIsland_Gym_EventScript_Celio_8
# 122 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Celio_Text_6, MSGBOX_AUTOCLOSE
	end

OneIsland_Gym_EventScript_Celio_2:
# 99 "data/maps/OneIsland_Gym/scripts.pory"
	setvar VAR_SEVII_ONE, SEVII_ONE_SPA_PART
# 100 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Celio_Text_0
# 101 "data/maps/OneIsland_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 102 "data/maps/OneIsland_Gym/scripts.pory"
	message OneIsland_Gym_EventScript_Celio_Text_1
# 103 "data/maps/OneIsland_Gym/scripts.pory"
	waitfanfare
# 104 "data/maps/OneIsland_Gym/scripts.pory"
	waitmessage
# 105 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Celio_Text_2
# 106 "data/maps/OneIsland_Gym/scripts.pory"
	release
	end

OneIsland_Gym_EventScript_Celio_5:
# 110 "data/maps/OneIsland_Gym/scripts.pory"
	setvar VAR_SEVII_ONE, SEVII_ONE_SPA_DONE
# 111 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Celio_Text_3
# 112 "data/maps/OneIsland_Gym/scripts.pory"
	giveitem ITEM_METAL_COAT
# 113 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Celio_Text_4
# 114 "data/maps/OneIsland_Gym/scripts.pory"
	release
	end

OneIsland_Gym_EventScript_Celio_8:
# 119 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Celio_Text_5, MSGBOX_AUTOCLOSE
	end


OneIsland_Gym_EventScript_Defeated::
# 127 "data/maps/OneIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_BADGE01_GET
# 128 "data/maps/OneIsland_Gym/scripts.pory"
	settrainerflag TRAINER_DIRK
# 129 "data/maps/OneIsland_Gym/scripts.pory"
	settrainerflag TRAINER_ORRIN
# 130 "data/maps/OneIsland_Gym/scripts.pory"
	settrainerflag TRAINER_WES
# 131 "data/maps/OneIsland_Gym/scripts.pory"
	message OneIsland_Gym_EventScript_Defeated_Text_0
# 132 "data/maps/OneIsland_Gym/scripts.pory"
	waitmessage
# 133 "data/maps/OneIsland_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 134 "data/maps/OneIsland_Gym/scripts.pory"
	waitfanfare
# 135 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Defeated_Text_1
# 136 "data/maps/OneIsland_Gym/scripts.pory"
	release
	end


OneIsland_Gym_EventScript_Dirk::
# 151 "data/maps/OneIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_DIRK, OneIsland_Gym_Text_DirkIntro, OneIsland_Gym_Text_DirkDefeat
# 152 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Dirk_Text_0, MSGBOX_AUTOCLOSE
	end


OneIsland_Gym_EventScript_Orrin::
# 165 "data/maps/OneIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_ORRIN, OneIsland_Gym_Text_OrrinIntro, OneIsland_Gym_Text_OrrinDefeat
# 166 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Orrin_Text_0, MSGBOX_AUTOCLOSE
	end


OneIsland_Gym_EventScript_Wes::
# 180 "data/maps/OneIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_WES, OneIsland_Gym_Text_WesIntro, OneIsland_Gym_Text_WesDefeat, OneIsland_Gym_EventScript_WesCord
# 181 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_unset FLAG_SEVII_SWITCHBOARD_CORD, OneIsland_Gym_EventScript_Wes_2
OneIsland_Gym_EventScript_Wes_1:
# 184 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Wes_Text_0, MSGBOX_AUTOCLOSE
	end

OneIsland_Gym_EventScript_Wes_2:
# 182 "data/maps/OneIsland_Gym/scripts.pory"
	goto OneIsland_Gym_EventScript_WesCord
	goto OneIsland_Gym_EventScript_Wes_1


OneIsland_Gym_EventScript_WesCord::
# 189 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_unset FLAG_SEVII_SWITCHBOARD_CORD, OneIsland_Gym_EventScript_WesCord_2
OneIsland_Gym_EventScript_WesCord_1:
# 198 "data/maps/OneIsland_Gym/scripts.pory"
	release
	end

OneIsland_Gym_EventScript_WesCord_2:
# 190 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_WesCord_Text_0
# 191 "data/maps/OneIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_SWITCHBOARD_CORD
# 192 "data/maps/OneIsland_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 193 "data/maps/OneIsland_Gym/scripts.pory"
	message OneIsland_Gym_EventScript_WesCord_Text_1
# 194 "data/maps/OneIsland_Gym/scripts.pory"
	waitfanfare
# 195 "data/maps/OneIsland_Gym/scripts.pory"
	waitmessage
# 196 "data/maps/OneIsland_Gym/scripts.pory"
	closemessage
	goto OneIsland_Gym_EventScript_WesCord_1


OneIsland_Gym_EventScript_Socket_Text_0:
# 25 "data/maps/OneIsland_Gym/scripts.pory"
	.string "{PLAYER} plugged in one end of a cord.\p"
	.string "The other end goes in another socket.\n"
	.string "It reaches two along, and no further.$"

OneIsland_Gym_EventScript_Socket_Text_1:
# 30 "data/maps/OneIsland_Gym/scripts.pory"
	.string "The other end clicked in, and the two\n"
	.string "shapes lit up!$"

OneIsland_Gym_EventScript_Socket_Text_2:
# 33 "data/maps/OneIsland_Gym/scripts.pory"
	.string "{PLAYER} pulled the cord out, both\n"
	.string "ends of it.$"

OneIsland_Gym_EventScript_Socket_Text_3:
# 36 "data/maps/OneIsland_Gym/scripts.pory"
	.string "The cord won't reach that far.$"

OneIsland_Gym_EventScript_Socket_Text_4:
# 39 "data/maps/OneIsland_Gym/scripts.pory"
	.string "All three cords are in the board. Pull\n"
	.string "one out first.$"

OneIsland_Gym_EventScript_Socket_Text_5:
# 41 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Both cords are in the board. Pull one\n"
	.string "out first.$"

OneIsland_Gym_EventScript_Socket_Text_6:
# 45 "data/maps/OneIsland_Gym/scripts.pory"
	.string "{PLAYER} took the loose end out\n"
	.string "again.$"

OneIsland_Gym_EventScript_Guide_Text_0:
# 66 "data/maps/OneIsland_Gym/scripts.pory"
	.string "That's the League's first Badge, and\n"
	.string "you're the first to have it! One\l"
	.string "Island's very proud of you.$"

OneIsland_Gym_EventScript_Guide_Text_1:
# 68 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Hey, Champion! Welcome to the first Gym\n"
	.string "in the Sevii League!\p"
	.string "Celio wired this place himself. Every\n"
	.string "warp pad has a shape on it, and so has\l"
	.string "every socket on that board.\p"
	.string "Join two sockets with a cord and those\n"
	.string "two pads take you to each other. You've\l"
	.string "got two cords to start with.\p"
	.string "Celio's behind the diamond. I counted,\n"
	.string "and two cords aren't enough. Somebody\l"
	.string "in here has a third.\p"
	.string "Celio uses Steel-type Pokémon. Bring\n"
	.string "something with Fire, Fighting or Ground\l"
	.string "moves!$"

OneIsland_Gym_EventScript_Statue_Text_0:
# 76 "data/maps/OneIsland_Gym/scripts.pory"
	.string "One Island Pokémon Gym\p"
	.string "Celio's certified Trainers:\n"
	.string "{PLAYER}$"

OneIsland_Gym_EventScript_Statue_Text_1:
# 78 "data/maps/OneIsland_Gym/scripts.pory"
	.string "One Island Pokémon Gym\p"
	.string "Celio's certified Trainers:\n"
	.string "None yet.$"

OneIsland_Gym_EventScript_Counter_Text_0:
# 85 "data/maps/OneIsland_Gym/scripts.pory"
	.string "It's a box with a dial. The needle hasn't\n"
	.string "come back out of the red since your\l"
	.string "battle with Celio.\p"
	.string "A little plate says “With the\n"
	.string "compliments of Grand Table”.$"

OneIsland_Gym_EventScript_Counter_Text_1:
# 87 "data/maps/OneIsland_Gym/scripts.pory"
	.string "It's a box with a dial. The needle's\n"
	.string "resting in the green.\p"
	.string "A little plate says “With the\n"
	.string "compliments of Grand Table”.$"

OneIsland_Gym_EventScript_Celio_Text_0:
# 100 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Ember Spa rang? Too hot by how much?\n"
	.string "Nine degrees?\p"
	.string "Oh no. Sorry. That'll be the relay. I\n"
	.string "fitted it myself, so it's my fault,\l"
	.string "really.\p"
	.string "Here, take this one. It only goes in one\n"
	.string "way round.$"

OneIsland_Gym_EventScript_Celio_Text_1:
# 102 "data/maps/OneIsland_Gym/scripts.pory"
	.string "{PLAYER} took the relay from Celio!$"

OneIsland_Gym_EventScript_Celio_Text_2:
# 105 "data/maps/OneIsland_Gym/scripts.pory"
	.string "It goes in the back of the counter, the\n"
	.string "box with the dial. Mind the steam.\p"
	.string "I'd go myself, but somebody might come\n"
	.string "for a battle. You, for example! Whenever\l"
	.string "you're ready.$"

OneIsland_Gym_EventScript_Celio_Text_3:
# 111 "data/maps/OneIsland_Gym/scripts.pory"
	.string "It works? And the needle went into the\n"
	.string "red, then came back? How long did it\l"
	.string "take?\p"
	.string "That's odd. A counter adds up visitors.\n"
	.string "It shouldn't care about hot water at\l"
	.string "all.\p"
	.string "Sorry, I'm thinking out loud. You've\n"
	.string "saved everyone's toes. Please take\l"
	.string "this!$"

OneIsland_Gym_EventScript_Celio_Text_4:
# 113 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Grand Table gave us a counter for every\n"
	.string "Gym, you know. They're paying for all of\l"
	.string "it. I ought to read the manual properly.$"

OneIsland_Gym_EventScript_Celio_Text_5:
# 119 "data/maps/OneIsland_Gym/scripts.pory"
	.string "The relay goes in the back of the\n"
	.string "counter at Ember Spa, up Kindle Road.\l"
	.string "Sorry to send you so far!$"

OneIsland_Gym_EventScript_Celio_Text_6:
# 122 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Seven to go! Two Island's the nearest.\n"
	.string "It's twenty minutes on the ferry, or\l"
	.string "nineteen with the wind behind you.\p"
	.string "Some of the other Leaders have gone\n"
	.string "out, I'm afraid. I did send a timetable.\l"
	.string "If a Gym's shut, ask about. People there\l"
	.string "are kind, and somebody will know.$"

OneIsland_Gym_EventScript_Defeated_Text_0:
# 131 "data/maps/OneIsland_Gym/scripts.pory"
	.string "{PLAYER} received the Alloy Badge\n"
	.string "from Celio!$"

OneIsland_Gym_EventScript_Defeated_Text_1:
# 135 "data/maps/OneIsland_Gym/scripts.pory"
	.string "It's the first one we've ever given out.\n"
	.string "I polished it twice. Three times, if you\l"
	.string "count this morning.\p"
	.string "An alloy's two metals that are stronger\n"
	.string "together than either is alone. That's\l"
	.string "what I'd like the islands to be.\p"
	.string "Oh! Look at the counter. It's gone right\n"
	.string "into the red. It's never done that\l"
	.string "before…\p"
	.string "It's only meant to count visitors.\n"
	.string "Sorry, never mind. Congratulations,\l"
	.string "{PLAYER}!$"

OneIsland_Gym_EventScript_Dirk_Text_0:
# 152 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Two pads in every room out here, mate.\n"
	.string "Once you've seen a shape, you know\l"
	.string "which room it belongs to. Write it down!$"

OneIsland_Gym_EventScript_Orrin_Text_0:
# 166 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Cords go in and out as often as you\n"
	.string "like. If you're stuck, go back to the\l"
	.string "first room and try another pair.$"

OneIsland_Gym_EventScript_Wes_Text_0:
# 184 "data/maps/OneIsland_Gym/scripts.pory"
	.string "You'll want all three cords in the board\n"
	.string "to reach the diamond.$"

OneIsland_Gym_EventScript_WesCord_Text_0:
# 190 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Here, this is the spare. Celio leaves it\n"
	.string "with me, because I'm the one who always\l"
	.string "knows where things are.$"

OneIsland_Gym_EventScript_WesCord_Text_1:
# 193 "data/maps/OneIsland_Gym/scripts.pory"
	.string "{PLAYER} got a third cord for the\n"
	.string "board!$"

OneIsland_Gym_Text_Intro::
# 140 "data/maps/OneIsland_Gym/scripts.pory"
	.string "You found the way through! Was it three\n"
	.string "cords? I hoped it would be three.\p"
	.string "I've never had a challenger before. I've\n"
	.string "practised this part, so please bear with\l"
	.string "me.\p"
	.string "Ahem. I'm Celio, the Leader of One\n"
	.string "Island Gym! I join things together, and\l"
	.string "steel is how I do it.\p"
	.string "Sorry, was that too loud? Let's begin!$"

OneIsland_Gym_Text_Defeat::
# 144 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Everything was connected properly, and\n"
	.string "you still beat me. How wonderful!$"

OneIsland_Gym_Text_DirkIntro::
# 156 "data/maps/OneIsland_Gym/scripts.pory"
	.string "They said it was a Steel Gym. I said, “I\n"
	.string "play metal.” And here I am!$"

OneIsland_Gym_Text_DirkDefeat::
# 160 "data/maps/OneIsland_Gym/scripts.pory"
	.string "That's my encore over.$"

OneIsland_Gym_Text_OrrinIntro::
# 170 "data/maps/OneIsland_Gym/scripts.pory"
	.string "I used to dig for ore on Mt. Ember. Now I\n"
	.string "stand about in a nice clean room. My\l"
	.string "Pokémon miss the digging!$"

OneIsland_Gym_Text_OrrinDefeat::
# 174 "data/maps/OneIsland_Gym/scripts.pory"
	.string "You've hit rock bottom. No, hang on. I\n"
	.string "have.$"

OneIsland_Gym_Text_WesIntro::
# 202 "data/maps/OneIsland_Gym/scripts.pory"
	.string "I carried every bit of this Gym off the\n"
	.string "ferry. Let's see if you can carry\l"
	.string "yourself!$"

OneIsland_Gym_Text_WesDefeat::
# 206 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Dropped it.$"
