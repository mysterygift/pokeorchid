NineIsland_Gym_MapScripts::
# 5 "data/maps/NineIsland_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, NineIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 8 "data/maps/NineIsland_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, NineIsland_Gym_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

NineIsland_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 6 "data/maps/NineIsland_Gym/scripts.pory"
	callnative SeviiQuietWalk_Reset
	return

NineIsland_Gym_MapScripts_MAP_SCRIPT_ON_RESUME:
# 9 "data/maps/NineIsland_Gym/scripts.pory"
	callnative SeviiQuietWalk_ShowBubbles
	return


NineIsland_Gym_EventScript_Seen::
# 15 "data/maps/NineIsland_Gym/scripts.pory"
	lockall
# 16 "data/maps/NineIsland_Gym/scripts.pory"
	playse SE_PIN
# 17 "data/maps/NineIsland_Gym/scripts.pory"
	applymovement VAR_LAST_TALKED, Common_Movement_ExclamationMark
# 18 "data/maps/NineIsland_Gym/scripts.pory"
	waitmovement 0
# 19 "data/maps/NineIsland_Gym/scripts.pory"
	playmoncry VAR_0x8006, CRY_MODE_NORMAL
# 20 "data/maps/NineIsland_Gym/scripts.pory"
	waitmoncry
# 21 "data/maps/NineIsland_Gym/scripts.pory"
	bufferspeciesname STR_VAR_1, VAR_0x8006
# 22 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Seen_Text_0
# 23 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 24 "data/maps/NineIsland_Gym/scripts.pory"
	warpsilent MAP_NINE_ISLAND_GYM, VAR_0x8004, VAR_0x8005
# 25 "data/maps/NineIsland_Gym/scripts.pory"
	waitstate
# 26 "data/maps/NineIsland_Gym/scripts.pory"
	releaseall
	end


NineIsland_Gym_EventScript_Sleeper::
# 31 "data/maps/NineIsland_Gym/scripts.pory"
	lock
# 32 "data/maps/NineIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE08_GET, NineIsland_Gym_EventScript_Sleeper_2
# 35 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Sleeper_Text_1
NineIsland_Gym_EventScript_Sleeper_1:
# 37 "data/maps/NineIsland_Gym/scripts.pory"
	release
	end

NineIsland_Gym_EventScript_Sleeper_2:
# 33 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Sleeper_Text_0
	goto NineIsland_Gym_EventScript_Sleeper_1


NineIsland_Gym_EventScript_Guide::
# 42 "data/maps/NineIsland_Gym/scripts.pory"
	lock
# 43 "data/maps/NineIsland_Gym/scripts.pory"
	faceplayer
# 44 "data/maps/NineIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE08_GET, NineIsland_Gym_EventScript_Guide_2
# 47 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Guide_Text_1
NineIsland_Gym_EventScript_Guide_1:
# 49 "data/maps/NineIsland_Gym/scripts.pory"
	release
	end

NineIsland_Gym_EventScript_Guide_2:
# 45 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Guide_Text_0
	goto NineIsland_Gym_EventScript_Guide_1


NineIsland_Gym_EventScript_Statue::
# 54 "data/maps/NineIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE08_GET, NineIsland_Gym_EventScript_Statue_1
# 57 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

NineIsland_Gym_EventScript_Statue_1:
# 55 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


NineIsland_Gym_EventScript_Counter::
# 62 "data/maps/NineIsland_Gym/scripts.pory"
	lockall
# 63 "data/maps/NineIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE08_GET, NineIsland_Gym_EventScript_Counter_2
# 66 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Counter_Text_1
NineIsland_Gym_EventScript_Counter_1:
# 68 "data/maps/NineIsland_Gym/scripts.pory"
	releaseall
	end

NineIsland_Gym_EventScript_Counter_2:
# 64 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Counter_Text_0
	goto NineIsland_Gym_EventScript_Counter_1


NineIsland_Gym_EventScript_Lance::
# 75 "data/maps/NineIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_LEADER_LANCE, NineIsland_Gym_Text_Intro, NineIsland_Gym_Text_Defeat, NineIsland_Gym_EventScript_Defeated, NO_MUSIC
# 76 "data/maps/NineIsland_Gym/scripts.pory"
	compare VAR_SEVII_STORY, SEVII_STORY_QUAKE
	goto_if_eq NineIsland_Gym_EventScript_Lance_3
NineIsland_Gym_EventScript_Lance_1:
# 80 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Lance_Text_1, MSGBOX_AUTOCLOSE
	end

NineIsland_Gym_EventScript_Lance_2:
# 77 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Lance_Text_0, MSGBOX_AUTOCLOSE
	end

NineIsland_Gym_EventScript_Lance_3:
# 76 "data/maps/NineIsland_Gym/scripts.pory"
	goto_if_unset FLAG_SEVII_CELIO_QUAKE, NineIsland_Gym_EventScript_Lance_2
	goto NineIsland_Gym_EventScript_Lance_1


NineIsland_Gym_EventScript_Defeated::
# 85 "data/maps/NineIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_BADGE08_GET
# 86 "data/maps/NineIsland_Gym/scripts.pory"
	settrainerflag TRAINER_GARRICK
# 87 "data/maps/NineIsland_Gym/scripts.pory"
	settrainerflag TRAINER_WYN
# 88 "data/maps/NineIsland_Gym/scripts.pory"
	message NineIsland_Gym_EventScript_Defeated_Text_0
# 89 "data/maps/NineIsland_Gym/scripts.pory"
	waitmessage
# 90 "data/maps/NineIsland_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 91 "data/maps/NineIsland_Gym/scripts.pory"
	waitfanfare
# 92 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Defeated_Text_1
# 93 "data/maps/NineIsland_Gym/scripts.pory"
	giveitem ITEM_LIFE_ORB
# 94 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 95 "data/maps/NineIsland_Gym/scripts.pory"
	delay 30
# 96 "data/maps/NineIsland_Gym/scripts.pory"
	playse SE_M_EARTHQUAKE
# 97 "data/maps/NineIsland_Gym/scripts.pory"
	setvar VAR_0x8004, 2
# 98 "data/maps/NineIsland_Gym/scripts.pory"
	setvar VAR_0x8005, 2
# 99 "data/maps/NineIsland_Gym/scripts.pory"
	setvar VAR_0x8006, 20
# 100 "data/maps/NineIsland_Gym/scripts.pory"
	setvar VAR_0x8007, 6
# 101 "data/maps/NineIsland_Gym/scripts.pory"
	special ShakeCamera
# 102 "data/maps/NineIsland_Gym/scripts.pory"
	waitstate
# 103 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Defeated_Text_2
# 104 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 105 "data/maps/NineIsland_Gym/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 106 "data/maps/NineIsland_Gym/scripts.pory"
	playse SE_M_ROCK_THROW
# 107 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Defeated_Text_3
# 108 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 109 "data/maps/NineIsland_Gym/scripts.pory"
	delay 40
# 110 "data/maps/NineIsland_Gym/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 111 "data/maps/NineIsland_Gym/scripts.pory"
	setvar VAR_SEVII_STORY, SEVII_STORY_QUAKE
# 112 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Defeated_Text_4, MSGBOX_YESNO
# 113 "data/maps/NineIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq NineIsland_Gym_EventScript_Defeated_2
# 118 "data/maps/NineIsland_Gym/scripts.pory"
	closemessage
# 119 "data/maps/NineIsland_Gym/scripts.pory"
	playmoncry SPECIES_DRAGONITE, CRY_MODE_NORMAL
# 120 "data/maps/NineIsland_Gym/scripts.pory"
	waitmoncry
# 121 "data/maps/NineIsland_Gym/scripts.pory"
	warp MAP_ONE_ISLAND, 0
# 122 "data/maps/NineIsland_Gym/scripts.pory"
	waitstate
# 123 "data/maps/NineIsland_Gym/scripts.pory"
	release
	end

NineIsland_Gym_EventScript_Defeated_2:
# 114 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Defeated_Text_5
# 115 "data/maps/NineIsland_Gym/scripts.pory"
	release
	end


NineIsland_Gym_EventScript_Garrick::
# 138 "data/maps/NineIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_GARRICK, NineIsland_Gym_Text_GarrickIntro, NineIsland_Gym_Text_GarrickDefeat
# 139 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Garrick_Text_0, MSGBOX_AUTOCLOSE
	end


NineIsland_Gym_EventScript_Wyn::
# 152 "data/maps/NineIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_WYN, NineIsland_Gym_Text_WynIntro, NineIsland_Gym_Text_WynDefeat
# 153 "data/maps/NineIsland_Gym/scripts.pory"
	msgbox NineIsland_Gym_EventScript_Wyn_Text_0, MSGBOX_AUTOCLOSE
	end


NineIsland_Gym_EventScript_Seen_Text_0:
# 22 "data/maps/NineIsland_Gym/scripts.pory"
	.string "The {STR_VAR_1} has seen\n"
	.string "{PLAYER}! It nudged {PLAYER} all\l"
	.string "the way back to the stairs, quite\l"
	.string "gently.$"

NineIsland_Gym_EventScript_Sleeper_Text_0:
# 33 "data/maps/NineIsland_Gym/scripts.pory"
	.string "It opened one eye, saw who it was and\n"
	.string "closed it again.$"

NineIsland_Gym_EventScript_Sleeper_Text_1:
# 35 "data/maps/NineIsland_Gym/scripts.pory"
	.string "It's fast asleep. Every breath is a puff\n"
	.string "of warm air.$"

NineIsland_Gym_EventScript_Guide_Text_0:
# 45 "data/maps/NineIsland_Gym/scripts.pory"
	.string "You walked the whole hall, and then you\n"
	.string "beat Lance. The dragons will be talking\l"
	.string "about it for weeks.\p"
	.string "Well. Snoring about it.$"

NineIsland_Gym_EventScript_Guide_Text_1:
# 47 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Hey, Champion! Lance's dragons are\n"
	.string "guarding the hall for him. They won't\l"
	.string "hurt a soul.\p"
	.string "Before you go up the first stairs,\n"
	.string "watch them for a little while. They're\l"
	.string "creatures of habit, like Lance.$"

NineIsland_Gym_EventScript_Statue_Text_0:
# 55 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Nine Island Pokémon Gym\p"
	.string "Lance's certified Trainers:\n"
	.string "{PLAYER}$"

NineIsland_Gym_EventScript_Statue_Text_1:
# 57 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Nine Island Pokémon Gym\p"
	.string "Lance's certified Trainers:\n"
	.string "None yet.$"

NineIsland_Gym_EventScript_Counter_Text_0:
# 64 "data/maps/NineIsland_Gym/scripts.pory"
	.string "It's a Grand Table counter. The glass\n"
	.string "over the dial has cracked right across,\l"
	.string "and the needle's bent against the stop.$"

NineIsland_Gym_EventScript_Counter_Text_1:
# 66 "data/maps/NineIsland_Gym/scripts.pory"
	.string "It's a Grand Table counter. Its needle\n"
	.string "trembles, a long way into the red. Lance\l"
	.string "has hung his cape over it.$"

NineIsland_Gym_EventScript_Lance_Text_0:
# 77 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Go to One Island. Celio's machine is the\n"
	.string "heart of all this, and something has\l"
	.string "torn it out.$"

NineIsland_Gym_EventScript_Lance_Text_1:
# 80 "data/maps/NineIsland_Gym/scripts.pory"
	.string "The dragons have taken to you. I saw it\n"
	.string "on the walk up. Not one of them meant it\l"
	.string "when it sent you back.$"

NineIsland_Gym_EventScript_Defeated_Text_0:
# 88 "data/maps/NineIsland_Gym/scripts.pory"
	.string "{PLAYER} received the Apex Badge\n"
	.string "from Lance!$"

NineIsland_Gym_EventScript_Defeated_Text_1:
# 92 "data/maps/NineIsland_Gym/scripts.pory"
	.string "The Apex Badge. The very top of the\n"
	.string "Rock, and the end of the League.\p"
	.string "You've earned this too. It's what I\n"
	.string "carry when I don't intend to lose. I'll\l"
	.string "find another.$"

NineIsland_Gym_EventScript_Defeated_Text_2:
# 103 "data/maps/NineIsland_Gym/scripts.pory"
	.string "The floor shook. Every dragon in the\n"
	.string "hall is awake!$"

NineIsland_Gym_EventScript_Defeated_Text_3:
# 107 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Then the lamps went out.$"

NineIsland_Gym_EventScript_Defeated_Text_4:
# 112 "data/maps/NineIsland_Gym/scripts.pory"
	.string "That was no earthquake. Look at the\n"
	.string "counter. Its glass broke the moment our\l"
	.string "battle ended.\p"
	.string "I've been watching those boxes for a\n"
	.string "week. They aren't counting visitors.\l"
	.string "They're drinking every battle in.\p"
	.string "And my Dragonite says One Island has\n"
	.string "gone dark. Every light, from the harbour\l"
	.string "to the Net Center.\p"
	.string "Celio's machine is there. I'd stake the\n"
	.string "Badge on it. Dragonite can carry you, if\l"
	.string "you'll go now.$"

NineIsland_Gym_EventScript_Defeated_Text_5:
# 114 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Then the ferry. But don't wait for the\n"
	.string "wind.$"

NineIsland_Gym_EventScript_Garrick_Text_0:
# 139 "data/maps/NineIsland_Gym/scripts.pory"
	.string "They don't mind the stairs, you know.\n"
	.string "You're quite safe on those.$"

NineIsland_Gym_EventScript_Wyn_Text_0:
# 153 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Lance raised half of them from eggs. He\n"
	.string "knows when each one turns over in its\l"
	.string "sleep. I'm still learning.$"

NineIsland_Gym_Text_Intro::
# 127 "data/maps/NineIsland_Gym/scripts.pory"
	.string "You walked the whole hall. Some of them\n"
	.string "must have seen you. I'd guess more than\l"
	.string "once.\p"
	.string "And you came anyway. Good.\p"
	.string "I came to Nine Island to see the nests,\n"
	.string "and stayed to guard them. The village\l"
	.string "made me its Leader. I let them.\p"
	.string "I'm Lance. A Trainer of dragons, and the\n"
	.string "last Gym in the Sevii League.\p"
	.string "Show me the Trainer who beat Tosa!$"

NineIsland_Gym_Text_Defeat::
# 131 "data/maps/NineIsland_Gym/scripts.pory"
	.string "That's how it should be. Dragons are\n"
	.string "proud, and so am I. You've beaten both.$"

NineIsland_Gym_Text_GarrickIntro::
# 143 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Psst! Keep your voice down. We'll battle\n"
	.string "quietly.$"

NineIsland_Gym_Text_GarrickDefeat::
# 147 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Quietly beaten.$"

NineIsland_Gym_Text_WynIntro::
# 157 "data/maps/NineIsland_Gym/scripts.pory"
	.string "Every one of them has seen me at least\n"
	.string "twice today. They like me really.$"

NineIsland_Gym_Text_WynDefeat::
# 161 "data/maps/NineIsland_Gym/scripts.pory"
	.string "I'll be sent back down for that.$"
