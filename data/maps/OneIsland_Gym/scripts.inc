OneIsland_Gym_MapScripts::
# 14 "data/maps/OneIsland_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, OneIsland_Gym_MapScripts_MAP_SCRIPT_ON_LOAD
# 17 "data/maps/OneIsland_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, OneIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

OneIsland_Gym_MapScripts_MAP_SCRIPT_ON_LOAD:
# 15 "data/maps/OneIsland_Gym/scripts.pory"
	callnative SeviiSwitchboard_Draw
	return

OneIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 19 "data/maps/OneIsland_Gym/scripts.pory"
	compare VAR_SEVII_STORY, SEVII_STORY_QUAKE
	goto_if_ge OneIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
	return

OneIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 20 "data/maps/OneIsland_Gym/scripts.pory"
	setflag FLAG_TEMP_11
	return

OneIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 19 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_unset FLAG_SEVII_ARC_FINISHED, OneIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return


OneIsland_Gym_EventScript_Socket::
# 26 "data/maps/OneIsland_Gym/scripts.pory"
	lockall
# 27 "data/maps/OneIsland_Gym/scripts.pory"
	callnative SeviiSwitchboard_Socket
# 28 "data/maps/OneIsland_Gym/scripts.pory"
	switch VAR_RESULT
# 29 "data/maps/OneIsland_Gym/scripts.pory"
	case 0, OneIsland_Gym_EventScript_Socket_3
# 32 "data/maps/OneIsland_Gym/scripts.pory"
	case 1, OneIsland_Gym_EventScript_Socket_4
# 37 "data/maps/OneIsland_Gym/scripts.pory"
	case 2, OneIsland_Gym_EventScript_Socket_5
# 40 "data/maps/OneIsland_Gym/scripts.pory"
	case 3, OneIsland_Gym_EventScript_Socket_6
# 43 "data/maps/OneIsland_Gym/scripts.pory"
	case 4, OneIsland_Gym_EventScript_Socket_7
# 49 "data/maps/OneIsland_Gym/scripts.pory"
	case 5, OneIsland_Gym_EventScript_Socket_8
OneIsland_Gym_EventScript_Socket_1:
# 53 "data/maps/OneIsland_Gym/scripts.pory"
	releaseall
	end

OneIsland_Gym_EventScript_Socket_3:
# 30 "data/maps/OneIsland_Gym/scripts.pory"
	playse SE_CLICK
# 31 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Socket_Text_0
	goto OneIsland_Gym_EventScript_Socket_1

OneIsland_Gym_EventScript_Socket_4:
# 33 "data/maps/OneIsland_Gym/scripts.pory"
	playse SE_SWITCH
# 34 "data/maps/OneIsland_Gym/scripts.pory"
	waitse
# 35 "data/maps/OneIsland_Gym/scripts.pory"
	playse SE_M_THUNDERBOLT2
# 36 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Socket_Text_1
	goto OneIsland_Gym_EventScript_Socket_1

OneIsland_Gym_EventScript_Socket_5:
# 38 "data/maps/OneIsland_Gym/scripts.pory"
	playse SE_CLICK
# 39 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Socket_Text_2
	goto OneIsland_Gym_EventScript_Socket_1

OneIsland_Gym_EventScript_Socket_6:
# 41 "data/maps/OneIsland_Gym/scripts.pory"
	playse SE_FAILURE
# 42 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Socket_Text_3
	goto OneIsland_Gym_EventScript_Socket_1

OneIsland_Gym_EventScript_Socket_7:
# 44 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_SWITCHBOARD_CORD, OneIsland_Gym_EventScript_Socket_9
# 47 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Socket_Text_5
	goto OneIsland_Gym_EventScript_Socket_1

OneIsland_Gym_EventScript_Socket_8:
# 50 "data/maps/OneIsland_Gym/scripts.pory"
	playse SE_CLICK
# 51 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Socket_Text_6
	goto OneIsland_Gym_EventScript_Socket_1

OneIsland_Gym_EventScript_Socket_9:
# 45 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Socket_Text_4
	goto OneIsland_Gym_EventScript_Socket_1


OneIsland_Gym_EventScript_Pad::
# 58 "data/maps/OneIsland_Gym/scripts.pory"
	callnative SeviiSwitchboard_Pad
# 59 "data/maps/OneIsland_Gym/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq OneIsland_Gym_EventScript_Pad_2
OneIsland_Gym_EventScript_Pad_1:
	end

OneIsland_Gym_EventScript_Pad_2:
# 60 "data/maps/OneIsland_Gym/scripts.pory"
	lockall
# 61 "data/maps/OneIsland_Gym/scripts.pory"
	warpteleport MAP_ONE_ISLAND_GYM, VAR_0x8004, VAR_0x8005
# 62 "data/maps/OneIsland_Gym/scripts.pory"
	waitstate
# 63 "data/maps/OneIsland_Gym/scripts.pory"
	releaseall
	goto OneIsland_Gym_EventScript_Pad_1


OneIsland_Gym_EventScript_Guide::
# 69 "data/maps/OneIsland_Gym/scripts.pory"
	lock
# 70 "data/maps/OneIsland_Gym/scripts.pory"
	faceplayer
# 71 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE01_GET, OneIsland_Gym_EventScript_Guide_2
# 74 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Guide_Text_1
OneIsland_Gym_EventScript_Guide_1:
# 76 "data/maps/OneIsland_Gym/scripts.pory"
	release
	end

OneIsland_Gym_EventScript_Guide_2:
# 72 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Guide_Text_0
	goto OneIsland_Gym_EventScript_Guide_1


OneIsland_Gym_EventScript_Statue::
# 81 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE01_GET, OneIsland_Gym_EventScript_Statue_1
# 84 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

OneIsland_Gym_EventScript_Statue_1:
# 82 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


OneIsland_Gym_EventScript_Counter::
# 89 "data/maps/OneIsland_Gym/scripts.pory"
	lockall
# 90 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE01_GET, OneIsland_Gym_EventScript_Counter_2
# 93 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Counter_Text_1
OneIsland_Gym_EventScript_Counter_1:
# 95 "data/maps/OneIsland_Gym/scripts.pory"
	releaseall
	end

OneIsland_Gym_EventScript_Counter_2:
# 91 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Counter_Text_0
	goto OneIsland_Gym_EventScript_Counter_1


OneIsland_Gym_EventScript_Celio::
# 102 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_ARC_FINISHED, OneIsland_Gym_EventScript_Celio_3
OneIsland_Gym_EventScript_Celio_1:
# 105 "data/maps/OneIsland_Gym/scripts.pory"
	lock
# 106 "data/maps/OneIsland_Gym/scripts.pory"
	faceplayer
# 107 "data/maps/OneIsland_Gym/scripts.pory"
	compare VAR_SEVII_ONE, SEVII_ONE_SPA_ASKED
	goto_if_eq OneIsland_Gym_EventScript_Celio_7
# 116 "data/maps/OneIsland_Gym/scripts.pory"
	compare VAR_SEVII_ONE, SEVII_ONE_SPA_PART
	goto_if_eq OneIsland_Gym_EventScript_Celio_10
OneIsland_Gym_EventScript_Celio_9:
# 125 "data/maps/OneIsland_Gym/scripts.pory"
	compare VAR_SEVII_ONE, SEVII_ONE_SPA_FITTED
	goto_if_eq OneIsland_Gym_EventScript_Celio_13
# 133 "data/maps/OneIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_LEADER_CELIO, OneIsland_Gym_Text_Intro, OneIsland_Gym_Text_Defeat, OneIsland_Gym_EventScript_Defeated, NO_MUSIC
# 134 "data/maps/OneIsland_Gym/scripts.pory"
	compare VAR_SEVII_ONE, SEVII_ONE_SPA_PART
	goto_if_eq OneIsland_Gym_EventScript_Celio_18
# 138 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Celio_Text_6, MSGBOX_AUTOCLOSE
	end

OneIsland_Gym_EventScript_Celio_2:
# 103 "data/maps/OneIsland_Gym/scripts.pory"
	goto OneIsland_Gym_EventScript_Rematch
	goto OneIsland_Gym_EventScript_Celio_1

OneIsland_Gym_EventScript_Celio_3:
# 102 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE01_GET, OneIsland_Gym_EventScript_Celio_2
	goto OneIsland_Gym_EventScript_Celio_1

OneIsland_Gym_EventScript_Celio_7:
# 108 "data/maps/OneIsland_Gym/scripts.pory"
	setvar VAR_SEVII_ONE, SEVII_ONE_SPA_PART
# 109 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Celio_Text_0
# 110 "data/maps/OneIsland_Gym/scripts.pory"
	giveitem ITEM_RELAY
# 111 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Celio_Text_1
# 112 "data/maps/OneIsland_Gym/scripts.pory"
	release
	end

OneIsland_Gym_EventScript_Celio_10:
# 117 "data/maps/OneIsland_Gym/scripts.pory"
	checkitem ITEM_RELAY
# 118 "data/maps/OneIsland_Gym/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq OneIsland_Gym_EventScript_Celio_15
	goto OneIsland_Gym_EventScript_Celio_9

OneIsland_Gym_EventScript_Celio_13:
# 126 "data/maps/OneIsland_Gym/scripts.pory"
	setvar VAR_SEVII_ONE, SEVII_ONE_SPA_DONE
# 127 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Celio_Text_3
# 128 "data/maps/OneIsland_Gym/scripts.pory"
	giveitem ITEM_METAL_COAT
# 129 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Celio_Text_4
# 130 "data/maps/OneIsland_Gym/scripts.pory"
	release
	end

OneIsland_Gym_EventScript_Celio_15:
# 119 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Celio_Text_2
# 120 "data/maps/OneIsland_Gym/scripts.pory"
	giveitem ITEM_RELAY
# 121 "data/maps/OneIsland_Gym/scripts.pory"
	release
	end

OneIsland_Gym_EventScript_Celio_18:
# 135 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Celio_Text_5, MSGBOX_AUTOCLOSE
	end


OneIsland_Gym_EventScript_Defeated::
# 143 "data/maps/OneIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_BADGE01_GET
# 144 "data/maps/OneIsland_Gym/scripts.pory"
	settrainerflag TRAINER_DIRK
# 145 "data/maps/OneIsland_Gym/scripts.pory"
	settrainerflag TRAINER_ORRIN
# 146 "data/maps/OneIsland_Gym/scripts.pory"
	settrainerflag TRAINER_WES
# 147 "data/maps/OneIsland_Gym/scripts.pory"
	message OneIsland_Gym_EventScript_Defeated_Text_0
# 148 "data/maps/OneIsland_Gym/scripts.pory"
	waitmessage
# 149 "data/maps/OneIsland_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 150 "data/maps/OneIsland_Gym/scripts.pory"
	waitfanfare
# 151 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Defeated_Text_1
# 152 "data/maps/OneIsland_Gym/scripts.pory"
	release
	end


OneIsland_Gym_EventScript_Dirk::
# 167 "data/maps/OneIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_DIRK, OneIsland_Gym_Text_DirkIntro, OneIsland_Gym_Text_DirkDefeat
# 168 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Dirk_Text_0, MSGBOX_AUTOCLOSE
	end


OneIsland_Gym_EventScript_Orrin::
# 181 "data/maps/OneIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_ORRIN, OneIsland_Gym_Text_OrrinIntro, OneIsland_Gym_Text_OrrinDefeat
# 182 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Orrin_Text_0, MSGBOX_AUTOCLOSE
	end


OneIsland_Gym_EventScript_Wes::
# 196 "data/maps/OneIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_WES, OneIsland_Gym_Text_WesIntro, OneIsland_Gym_Text_WesDefeat, OneIsland_Gym_EventScript_WesCord
# 197 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_unset FLAG_SEVII_SWITCHBOARD_CORD, OneIsland_Gym_EventScript_Wes_2
OneIsland_Gym_EventScript_Wes_1:
# 200 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Wes_Text_0, MSGBOX_AUTOCLOSE
	end

OneIsland_Gym_EventScript_Wes_2:
# 198 "data/maps/OneIsland_Gym/scripts.pory"
	goto OneIsland_Gym_EventScript_WesCord
	goto OneIsland_Gym_EventScript_Wes_1


OneIsland_Gym_EventScript_WesCord::
# 205 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_unset FLAG_SEVII_SWITCHBOARD_CORD, OneIsland_Gym_EventScript_WesCord_2
OneIsland_Gym_EventScript_WesCord_1:
# 214 "data/maps/OneIsland_Gym/scripts.pory"
	release
	end

OneIsland_Gym_EventScript_WesCord_2:
# 206 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_WesCord_Text_0
# 207 "data/maps/OneIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_SWITCHBOARD_CORD
# 208 "data/maps/OneIsland_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 209 "data/maps/OneIsland_Gym/scripts.pory"
	message OneIsland_Gym_EventScript_WesCord_Text_1
# 210 "data/maps/OneIsland_Gym/scripts.pory"
	waitfanfare
# 211 "data/maps/OneIsland_Gym/scripts.pory"
	waitmessage
# 212 "data/maps/OneIsland_Gym/scripts.pory"
	closemessage
	goto OneIsland_Gym_EventScript_WesCord_1


OneIsland_Gym_EventScript_Rematch::
# 229 "data/maps/OneIsland_Gym/scripts.pory"
	lock
# 230 "data/maps/OneIsland_Gym/scripts.pory"
	faceplayer
# 231 "data/maps/OneIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_DAILY_CELIO, OneIsland_Gym_EventScript_Rematch_2
# 236 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Rematch_Text_1, MSGBOX_YESNO
# 237 "data/maps/OneIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq OneIsland_Gym_EventScript_Rematch_5
# 242 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Rematch_Text_3
# 243 "data/maps/OneIsland_Gym/scripts.pory"
	closemessage
# 244 "data/maps/OneIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_CELIO_2, OneIsland_Gym_Text_RematchDefeat
# 245 "data/maps/OneIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_DAILY_CELIO
# 246 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Rematch_Text_4
# 247 "data/maps/OneIsland_Gym/scripts.pory"
	release
	end

OneIsland_Gym_EventScript_Rematch_2:
# 232 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Rematch_Text_0
# 233 "data/maps/OneIsland_Gym/scripts.pory"
	release
	end

OneIsland_Gym_EventScript_Rematch_5:
# 238 "data/maps/OneIsland_Gym/scripts.pory"
	msgbox OneIsland_Gym_EventScript_Rematch_Text_2
# 239 "data/maps/OneIsland_Gym/scripts.pory"
	release
	end


OneIsland_Gym_EventScript_Socket_Text_0:
# 31 "data/maps/OneIsland_Gym/scripts.pory"
	.string "{PLAYER} plugged in one end of a cord.\p"
	.string "The other end goes in another socket.\n"
	.string "It reaches two along, and no further.$"

OneIsland_Gym_EventScript_Socket_Text_1:
# 36 "data/maps/OneIsland_Gym/scripts.pory"
	.string "The other end clicked in, and the two\n"
	.string "shapes lit up!$"

OneIsland_Gym_EventScript_Socket_Text_2:
# 39 "data/maps/OneIsland_Gym/scripts.pory"
	.string "{PLAYER} pulled the cord out, both\n"
	.string "ends of it.$"

OneIsland_Gym_EventScript_Socket_Text_3:
# 42 "data/maps/OneIsland_Gym/scripts.pory"
	.string "The cord won't reach that far.$"

OneIsland_Gym_EventScript_Socket_Text_4:
# 45 "data/maps/OneIsland_Gym/scripts.pory"
	.string "All three cords are in the board. Pull\n"
	.string "one out first.$"

OneIsland_Gym_EventScript_Socket_Text_5:
# 47 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Both cords are in the board. Pull one\n"
	.string "out first.$"

OneIsland_Gym_EventScript_Socket_Text_6:
# 51 "data/maps/OneIsland_Gym/scripts.pory"
	.string "{PLAYER} took the loose end out\n"
	.string "again.$"

OneIsland_Gym_EventScript_Guide_Text_0:
# 72 "data/maps/OneIsland_Gym/scripts.pory"
	.string "That's the League's first Badge, and\n"
	.string "you're the first to have it! One\l"
	.string "Island's very proud of you.$"

OneIsland_Gym_EventScript_Guide_Text_1:
# 74 "data/maps/OneIsland_Gym/scripts.pory"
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
# 82 "data/maps/OneIsland_Gym/scripts.pory"
	.string "One Island Pokémon Gym\p"
	.string "Celio's certified Trainers:\n"
	.string "{PLAYER}$"

OneIsland_Gym_EventScript_Statue_Text_1:
# 84 "data/maps/OneIsland_Gym/scripts.pory"
	.string "One Island Pokémon Gym\p"
	.string "Celio's certified Trainers:\n"
	.string "None yet.$"

OneIsland_Gym_EventScript_Counter_Text_0:
# 91 "data/maps/OneIsland_Gym/scripts.pory"
	.string "It's a box with a dial. The needle hasn't\n"
	.string "come back out of the red since your\l"
	.string "battle with Celio.\p"
	.string "A little plate says “With the\n"
	.string "compliments of Grand Table”.$"

OneIsland_Gym_EventScript_Counter_Text_1:
# 93 "data/maps/OneIsland_Gym/scripts.pory"
	.string "It's a box with a dial. The needle's\n"
	.string "resting in the green.\p"
	.string "A little plate says “With the\n"
	.string "compliments of Grand Table”.$"

OneIsland_Gym_EventScript_Celio_Text_0:
# 109 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Ember Spa rang? Too hot by how much?\n"
	.string "Nine degrees?\p"
	.string "Oh no. Sorry. That'll be the relay. I\n"
	.string "fitted it myself, so it's my fault,\l"
	.string "really.\p"
	.string "Here, take this one. It only goes in one\n"
	.string "way round.$"

OneIsland_Gym_EventScript_Celio_Text_1:
# 111 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Give it to the attendant at the Spa.\n"
	.string "She'll know the box, it's the one with\l"
	.string "the dial. Mind the steam.\p"
	.string "I'd go myself, but somebody might come\n"
	.string "for a battle. You, for example! Whenever\l"
	.string "you're ready.$"

OneIsland_Gym_EventScript_Celio_Text_2:
# 119 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Oh! I never actually gave you the relay,\n"
	.string "did I? Sorry. Here it is.$"

OneIsland_Gym_EventScript_Celio_Text_3:
# 127 "data/maps/OneIsland_Gym/scripts.pory"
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
# 129 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Grand Table gave us a counter for every\n"
	.string "Gym, you know. They're paying for all of\l"
	.string "it. I ought to read the manual properly.$"

OneIsland_Gym_EventScript_Celio_Text_5:
# 135 "data/maps/OneIsland_Gym/scripts.pory"
	.string "The relay's for the attendant at Ember\n"
	.string "Spa, up Kindle Road. Sorry to send you\l"
	.string "so far!$"

OneIsland_Gym_EventScript_Celio_Text_6:
# 138 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Seven to go! Two Island's the nearest.\n"
	.string "It's twenty minutes on the ferry, or\l"
	.string "nineteen with the wind behind you.\p"
	.string "Some of the other Leaders have gone\n"
	.string "out, I'm afraid. I did send a timetable.\l"
	.string "If a Gym's shut, ask about. People there\l"
	.string "are kind, and somebody will know.$"

OneIsland_Gym_EventScript_Defeated_Text_0:
# 147 "data/maps/OneIsland_Gym/scripts.pory"
	.string "{PLAYER} received the Alloy Badge\n"
	.string "from Celio!$"

OneIsland_Gym_EventScript_Defeated_Text_1:
# 151 "data/maps/OneIsland_Gym/scripts.pory"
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
# 168 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Two pads in every room out here, mate.\n"
	.string "Once you've seen a shape, you know\l"
	.string "which room it belongs to. Write it down!$"

OneIsland_Gym_EventScript_Orrin_Text_0:
# 182 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Cords go in and out as often as you\n"
	.string "like. If you're stuck, go back to the\l"
	.string "first room and try another pair.$"

OneIsland_Gym_EventScript_Wes_Text_0:
# 200 "data/maps/OneIsland_Gym/scripts.pory"
	.string "You'll want all three cords in the board\n"
	.string "to reach the diamond.$"

OneIsland_Gym_EventScript_WesCord_Text_0:
# 206 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Here, this is the spare. Celio leaves it\n"
	.string "with me, because I'm the one who always\l"
	.string "knows where things are.$"

OneIsland_Gym_EventScript_WesCord_Text_1:
# 209 "data/maps/OneIsland_Gym/scripts.pory"
	.string "{PLAYER} got a third cord for the\n"
	.string "board!$"

OneIsland_Gym_EventScript_Rematch_Text_0:
# 232 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Sorry, I'm still mending the team from\n"
	.string "earlier. Tomorrow, please? I'll be ready\l"
	.string "by nine. Nine-ish.$"

OneIsland_Gym_EventScript_Rematch_Text_1:
# 236 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Another battle? Oh, yes please. I've\n"
	.string "rebuilt the whole team since last time.\l"
	.string "Well, retrained. Rebuilt sounds like I\l"
	.string "took them apart.\p"
	.string "Shall we?$"

OneIsland_Gym_EventScript_Rematch_Text_2:
# 238 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Oh. Of course. Sorry, I'll stop asking.\n"
	.string "No, I won't, actually.$"

OneIsland_Gym_EventScript_Rematch_Text_3:
# 242 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Right! Here's everything I've got, to\n"
	.string "three decimal places.$"

OneIsland_Gym_EventScript_Rematch_Text_4:
# 246 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Come back tomorrow? I'll have changed\n"
	.string "something. Probably the wrong thing,\l"
	.string "but something.$"

OneIsland_Gym_Text_Intro::
# 156 "data/maps/OneIsland_Gym/scripts.pory"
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
# 160 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Everything was connected properly, and\n"
	.string "you still beat me. How wonderful!$"

OneIsland_Gym_Text_DirkIntro::
# 172 "data/maps/OneIsland_Gym/scripts.pory"
	.string "They said it was a Steel Gym. I said, “I\n"
	.string "play metal.” And here I am!$"

OneIsland_Gym_Text_DirkDefeat::
# 176 "data/maps/OneIsland_Gym/scripts.pory"
	.string "That's my encore over.$"

OneIsland_Gym_Text_OrrinIntro::
# 186 "data/maps/OneIsland_Gym/scripts.pory"
	.string "I used to dig for ore on Mt. Ember. Now I\n"
	.string "stand about in a nice clean room. My\l"
	.string "Pokémon miss the digging!$"

OneIsland_Gym_Text_OrrinDefeat::
# 190 "data/maps/OneIsland_Gym/scripts.pory"
	.string "You've hit rock bottom. No, hang on. I\n"
	.string "have.$"

OneIsland_Gym_Text_WesIntro::
# 218 "data/maps/OneIsland_Gym/scripts.pory"
	.string "I carried every bit of this Gym off the\n"
	.string "ferry. Let's see if you can carry\l"
	.string "yourself!$"

OneIsland_Gym_Text_WesDefeat::
# 222 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Dropped it.$"

OneIsland_Gym_Text_RematchDefeat::
# 251 "data/maps/OneIsland_Gym/scripts.pory"
	.string "Beaten again, and by more than last\n"
	.string "time. I measured.$"
