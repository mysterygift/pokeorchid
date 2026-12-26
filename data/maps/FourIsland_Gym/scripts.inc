FourIsland_Gym_MapScripts::
# 12 "data/maps/FourIsland_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, FourIsland_Gym_MapScripts_MAP_SCRIPT_ON_LOAD
# 15 "data/maps/FourIsland_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, FourIsland_Gym_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

FourIsland_Gym_MapScripts_MAP_SCRIPT_ON_LOAD:
# 13 "data/maps/FourIsland_Gym/scripts.pory"
	callnative SeviiColdCount_Draw
	return

FourIsland_Gym_MapScripts_MAP_SCRIPT_ON_RESUME:
# 16 "data/maps/FourIsland_Gym/scripts.pory"
	callnative SeviiColdCount_ShowGauge
	return


FourIsland_Gym_EventScript_TooCold::
# 21 "data/maps/FourIsland_Gym/scripts.pory"
	lockall
# 22 "data/maps/FourIsland_Gym/scripts.pory"
	playse SE_M_ICY_WIND
# 23 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_TooCold_Text_0
# 24 "data/maps/FourIsland_Gym/scripts.pory"
	closemessage
# 25 "data/maps/FourIsland_Gym/scripts.pory"
	warpsilent MAP_FOUR_ISLAND_GYM, VAR_0x8004, VAR_0x8005
# 26 "data/maps/FourIsland_Gym/scripts.pory"
	waitstate
# 27 "data/maps/FourIsland_Gym/scripts.pory"
	releaseall
	end


FourIsland_Gym_EventScript_Stove::
# 32 "data/maps/FourIsland_Gym/scripts.pory"
	lockall
# 33 "data/maps/FourIsland_Gym/scripts.pory"
	callnative SeviiColdCount_Stove
# 34 "data/maps/FourIsland_Gym/scripts.pory"
	switch VAR_RESULT
# 35 "data/maps/FourIsland_Gym/scripts.pory"
	case 0, FourIsland_Gym_EventScript_Stove_3
# 37 "data/maps/FourIsland_Gym/scripts.pory"
	case 1, FourIsland_Gym_EventScript_Stove_4
# 39 "data/maps/FourIsland_Gym/scripts.pory"
	case 2, FourIsland_Gym_EventScript_Stove_5
# 41 "data/maps/FourIsland_Gym/scripts.pory"
	case 3, FourIsland_Gym_EventScript_Stove_6
FourIsland_Gym_EventScript_Stove_1:
# 55 "data/maps/FourIsland_Gym/scripts.pory"
	releaseall
	end

FourIsland_Gym_EventScript_Stove_3:
# 36 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Stove_Text_0
	goto FourIsland_Gym_EventScript_Stove_1

FourIsland_Gym_EventScript_Stove_4:
# 38 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Stove_Text_1
	goto FourIsland_Gym_EventScript_Stove_1

FourIsland_Gym_EventScript_Stove_5:
# 40 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Stove_Text_2
	goto FourIsland_Gym_EventScript_Stove_1

FourIsland_Gym_EventScript_Stove_6:
# 42 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Stove_Text_3, MSGBOX_YESNO
# 43 "data/maps/FourIsland_Gym/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq FourIsland_Gym_EventScript_Stove_7
	goto FourIsland_Gym_EventScript_Stove_1

FourIsland_Gym_EventScript_Stove_7:
# 44 "data/maps/FourIsland_Gym/scripts.pory"
	closemessage
# 45 "data/maps/FourIsland_Gym/scripts.pory"
	playse SE_M_FLAME_WHEEL
# 46 "data/maps/FourIsland_Gym/scripts.pory"
	callnative SeviiColdCount_Light
# 47 "data/maps/FourIsland_Gym/scripts.pory"
	waitse
# 48 "data/maps/FourIsland_Gym/scripts.pory"
	switch VAR_0x8004
# 49 "data/maps/FourIsland_Gym/scripts.pory"
	case 0, FourIsland_Gym_EventScript_Stove_10
# 50 "data/maps/FourIsland_Gym/scripts.pory"
	case 1, FourIsland_Gym_EventScript_Stove_11
# 51 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Stove_Text_6
	goto FourIsland_Gym_EventScript_Stove_1

FourIsland_Gym_EventScript_Stove_10:
# 49 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Stove_Text_4
	goto FourIsland_Gym_EventScript_Stove_1

FourIsland_Gym_EventScript_Stove_11:
# 50 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Stove_Text_5
	goto FourIsland_Gym_EventScript_Stove_1


FourIsland_Gym_EventScript_Bucket::
# 60 "data/maps/FourIsland_Gym/scripts.pory"
	lockall
# 61 "data/maps/FourIsland_Gym/scripts.pory"
	callnative SeviiColdCount_CheckBucket
# 62 "data/maps/FourIsland_Gym/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq FourIsland_Gym_EventScript_Bucket_2
# 67 "data/maps/FourIsland_Gym/scripts.pory"
	compare VAR_SEVII_GYM_PUZZLE_STOVES, 0
	goto_if_eq FourIsland_Gym_EventScript_Bucket_5
# 71 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Bucket_Text_2, MSGBOX_YESNO
# 72 "data/maps/FourIsland_Gym/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq FourIsland_Gym_EventScript_Bucket_8
FourIsland_Gym_EventScript_Bucket_4:
# 77 "data/maps/FourIsland_Gym/scripts.pory"
	releaseall
	end

FourIsland_Gym_EventScript_Bucket_2:
# 63 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Bucket_Text_0
# 64 "data/maps/FourIsland_Gym/scripts.pory"
	releaseall
	end

FourIsland_Gym_EventScript_Bucket_5:
# 68 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Bucket_Text_1
# 69 "data/maps/FourIsland_Gym/scripts.pory"
	callnative SeviiColdCount_TakeCoal
	goto FourIsland_Gym_EventScript_Bucket_4

FourIsland_Gym_EventScript_Bucket_8:
# 73 "data/maps/FourIsland_Gym/scripts.pory"
	callnative SeviiColdCount_TakeCoal
# 74 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Bucket_Text_3
	goto FourIsland_Gym_EventScript_Bucket_4


FourIsland_Gym_EventScript_Guide::
# 82 "data/maps/FourIsland_Gym/scripts.pory"
	lock
# 83 "data/maps/FourIsland_Gym/scripts.pory"
	faceplayer
# 84 "data/maps/FourIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE04_GET, FourIsland_Gym_EventScript_Guide_2
# 87 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Guide_Text_1
FourIsland_Gym_EventScript_Guide_1:
# 89 "data/maps/FourIsland_Gym/scripts.pory"
	release
	end

FourIsland_Gym_EventScript_Guide_2:
# 85 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Guide_Text_0
	goto FourIsland_Gym_EventScript_Guide_1


FourIsland_Gym_EventScript_Statue::
# 94 "data/maps/FourIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE04_GET, FourIsland_Gym_EventScript_Statue_1
# 97 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Statue_Text_1, MSGBOX_SIGN
	return

FourIsland_Gym_EventScript_Statue_1:
# 95 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Statue_Text_0, MSGBOX_SIGN
	return


FourIsland_Gym_EventScript_Counter::
# 102 "data/maps/FourIsland_Gym/scripts.pory"
	lockall
# 103 "data/maps/FourIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE04_GET, FourIsland_Gym_EventScript_Counter_2
# 106 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Counter_Text_1
FourIsland_Gym_EventScript_Counter_1:
# 108 "data/maps/FourIsland_Gym/scripts.pory"
	releaseall
	end

FourIsland_Gym_EventScript_Counter_2:
# 104 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Counter_Text_0
	goto FourIsland_Gym_EventScript_Counter_1


FourIsland_Gym_EventScript_Lorelei::
# 115 "data/maps/FourIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_ARC_FINISHED, FourIsland_Gym_EventScript_Lorelei_3
FourIsland_Gym_EventScript_Lorelei_1:
# 118 "data/maps/FourIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_LEADER_LORELEI, FourIsland_Gym_Text_Intro, FourIsland_Gym_Text_Defeat, FourIsland_Gym_EventScript_Defeated, NO_MUSIC
# 119 "data/maps/FourIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE05_GET, FourIsland_Gym_EventScript_Lorelei_7
# 122 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Lorelei_Text_1, MSGBOX_AUTOCLOSE
FourIsland_Gym_EventScript_Lorelei_6:
	end

FourIsland_Gym_EventScript_Lorelei_2:
# 116 "data/maps/FourIsland_Gym/scripts.pory"
	goto FourIsland_Gym_EventScript_Rematch
	goto FourIsland_Gym_EventScript_Lorelei_1

FourIsland_Gym_EventScript_Lorelei_3:
# 115 "data/maps/FourIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_BADGE04_GET, FourIsland_Gym_EventScript_Lorelei_2
	goto FourIsland_Gym_EventScript_Lorelei_1

FourIsland_Gym_EventScript_Lorelei_7:
# 120 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Lorelei_Text_0, MSGBOX_AUTOCLOSE
	goto FourIsland_Gym_EventScript_Lorelei_6


FourIsland_Gym_EventScript_Defeated::
# 128 "data/maps/FourIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_BADGE04_GET
# 129 "data/maps/FourIsland_Gym/scripts.pory"
	settrainerflag TRAINER_SIGNE
# 130 "data/maps/FourIsland_Gym/scripts.pory"
	settrainerflag TRAINER_BRAM
# 131 "data/maps/FourIsland_Gym/scripts.pory"
	settrainerflag TRAINER_MAREN
# 132 "data/maps/FourIsland_Gym/scripts.pory"
	callnative SeviiColdCount_Redraw
# 133 "data/maps/FourIsland_Gym/scripts.pory"
	message FourIsland_Gym_EventScript_Defeated_Text_0
# 134 "data/maps/FourIsland_Gym/scripts.pory"
	waitmessage
# 135 "data/maps/FourIsland_Gym/scripts.pory"
	playfanfare MUS_OBTAIN_BADGE
# 136 "data/maps/FourIsland_Gym/scripts.pory"
	waitfanfare
# 137 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Defeated_Text_1
# 138 "data/maps/FourIsland_Gym/scripts.pory"
	giveitem ITEM_NEVER_MELT_ICE
# 139 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Defeated_Text_2
# 140 "data/maps/FourIsland_Gym/scripts.pory"
	release
	end


FourIsland_Gym_EventScript_LightTheirs::
# 155 "data/maps/FourIsland_Gym/scripts.pory"
	closemessage
# 156 "data/maps/FourIsland_Gym/scripts.pory"
	playse SE_M_FLAME_WHEEL
# 157 "data/maps/FourIsland_Gym/scripts.pory"
	callnative SeviiColdCount_Redraw
# 158 "data/maps/FourIsland_Gym/scripts.pory"
	waitse
	return


FourIsland_Gym_EventScript_Signe::
# 163 "data/maps/FourIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_SIGNE, FourIsland_Gym_Text_SigneIntro, FourIsland_Gym_Text_SigneDefeat, FourIsland_Gym_EventScript_SigneLit
# 164 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Signe_Text_0, MSGBOX_AUTOCLOSE
	end


FourIsland_Gym_EventScript_SigneLit::
# 169 "data/maps/FourIsland_Gym/scripts.pory"
	call FourIsland_Gym_EventScript_LightTheirs
# 170 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_SigneLit_Text_0
# 171 "data/maps/FourIsland_Gym/scripts.pory"
	release
	end


FourIsland_Gym_EventScript_Bram::
# 184 "data/maps/FourIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_BRAM, FourIsland_Gym_Text_BramIntro, FourIsland_Gym_Text_BramDefeat, FourIsland_Gym_EventScript_BramLit
# 185 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Bram_Text_0, MSGBOX_AUTOCLOSE
	end


FourIsland_Gym_EventScript_BramLit::
# 190 "data/maps/FourIsland_Gym/scripts.pory"
	call FourIsland_Gym_EventScript_LightTheirs
# 191 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_BramLit_Text_0
# 192 "data/maps/FourIsland_Gym/scripts.pory"
	release
	end


FourIsland_Gym_EventScript_Maren::
# 205 "data/maps/FourIsland_Gym/scripts.pory"
	trainerbattle_single TRAINER_MAREN, FourIsland_Gym_Text_MarenIntro, FourIsland_Gym_Text_MarenDefeat, FourIsland_Gym_EventScript_MarenLit
# 206 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Maren_Text_0, MSGBOX_AUTOCLOSE
	end


FourIsland_Gym_EventScript_MarenLit::
# 211 "data/maps/FourIsland_Gym/scripts.pory"
	call FourIsland_Gym_EventScript_LightTheirs
# 212 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_MarenLit_Text_0
# 213 "data/maps/FourIsland_Gym/scripts.pory"
	release
	end


FourIsland_Gym_EventScript_Rematch::
# 228 "data/maps/FourIsland_Gym/scripts.pory"
	lock
# 229 "data/maps/FourIsland_Gym/scripts.pory"
	faceplayer
# 230 "data/maps/FourIsland_Gym/scripts.pory"
	goto_if_set FLAG_SEVII_DAILY_LORELEI, FourIsland_Gym_EventScript_Rematch_2
# 235 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Rematch_Text_1, MSGBOX_YESNO
# 236 "data/maps/FourIsland_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq FourIsland_Gym_EventScript_Rematch_5
# 241 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Rematch_Text_3
# 242 "data/maps/FourIsland_Gym/scripts.pory"
	closemessage
# 243 "data/maps/FourIsland_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_LORELEI_2, FourIsland_Gym_Text_RematchDefeat
# 244 "data/maps/FourIsland_Gym/scripts.pory"
	setflag FLAG_SEVII_DAILY_LORELEI
# 245 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Rematch_Text_4
# 246 "data/maps/FourIsland_Gym/scripts.pory"
	release
	end

FourIsland_Gym_EventScript_Rematch_2:
# 231 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Rematch_Text_0
# 232 "data/maps/FourIsland_Gym/scripts.pory"
	release
	end

FourIsland_Gym_EventScript_Rematch_5:
# 237 "data/maps/FourIsland_Gym/scripts.pory"
	msgbox FourIsland_Gym_EventScript_Rematch_Text_2
# 238 "data/maps/FourIsland_Gym/scripts.pory"
	release
	end


FourIsland_Gym_EventScript_TooCold_Text_0:
# 23 "data/maps/FourIsland_Gym/scripts.pory"
	.string "It's too cold to go another step!\n"
	.string "{PLAYER} ran back to the last warm\l"
	.string "stove.$"

FourIsland_Gym_EventScript_Stove_Text_0:
# 36 "data/maps/FourIsland_Gym/scripts.pory"
	.string "The stove's lit. {PLAYER} held out\n"
	.string "both hands. That's better!$"

FourIsland_Gym_EventScript_Stove_Text_1:
# 38 "data/maps/FourIsland_Gym/scripts.pory"
	.string "It's full of coal, but it isn't lit. One of\n"
	.string "Lorelei's Trainers is looking after it.$"

FourIsland_Gym_EventScript_Stove_Text_2:
# 40 "data/maps/FourIsland_Gym/scripts.pory"
	.string "The stove's empty, and {PLAYER} has\n"
	.string "no coal. There's a bucket of it by the\l"
	.string "door.$"

FourIsland_Gym_EventScript_Stove_Text_3:
# 42 "data/maps/FourIsland_Gym/scripts.pory"
	.string "The stove's empty. Light it with a lump\n"
	.string "of coal?$"

FourIsland_Gym_EventScript_Stove_Text_4:
# 49 "data/maps/FourIsland_Gym/scripts.pory"
	.string "The stove's lit, and the snow's melting\n"
	.string "round it! That was the last lump.$"

FourIsland_Gym_EventScript_Stove_Text_5:
# 50 "data/maps/FourIsland_Gym/scripts.pory"
	.string "The stove's lit, and the snow's melting\n"
	.string "round it! One lump left.$"

FourIsland_Gym_EventScript_Stove_Text_6:
# 51 "data/maps/FourIsland_Gym/scripts.pory"
	.string "The stove's lit, and the snow's melting\n"
	.string "round it! Two lumps left.$"

FourIsland_Gym_EventScript_Bucket_Text_0:
# 63 "data/maps/FourIsland_Gym/scripts.pory"
	.string "A bucket of coal. {PLAYER} already\n"
	.string "has three lumps, and that's all a coat\l"
	.string "will hold.$"

FourIsland_Gym_EventScript_Bucket_Text_1:
# 68 "data/maps/FourIsland_Gym/scripts.pory"
	.string "A bucket of coal, with a card on it.\n"
	.string "“Three lumps each. No more. L.”\p"
	.string "{PLAYER} took three lumps.$"

FourIsland_Gym_EventScript_Bucket_Text_2:
# 71 "data/maps/FourIsland_Gym/scripts.pory"
	.string "Fill up with three new lumps? The stoves\n"
	.string "{PLAYER} lit will go out.$"

FourIsland_Gym_EventScript_Bucket_Text_3:
# 74 "data/maps/FourIsland_Gym/scripts.pory"
	.string "{PLAYER} took three lumps. Out in the\n"
	.string "hall, the stoves went quiet.$"

FourIsland_Gym_EventScript_Guide_Text_0:
# 85 "data/maps/FourIsland_Gym/scripts.pory"
	.string "You did it! I'm off to stand by a stove.\n"
	.string "I can't feel my thumbs.$"

FourIsland_Gym_EventScript_Guide_Text_1:
# 87 "data/maps/FourIsland_Gym/scripts.pory"
	.string "H-hey, Champion! Welcome to Four\n"
	.string "Island's Gym! It's a bit fresh, isn't it?\p"
	.string "You can go twelve steps from a lit\n"
	.string "stove. Take one more, and the cold will\l"
	.string "send you back to the last warm one.\l"
	.string "Watch the thermometer!\p"
	.string "Some stoves belong to the Trainers.\n"
	.string "Beat one and theirs stays lit for good.\l"
	.string "The rest are empty.\p"
	.string "There's coal in that bucket, but only\n"
	.string "three lumps at a time. The trick's\l"
	.string "knowing which three stoves to spend\l"
	.string "them on.\p"
	.string "Lorelei uses Ice-type Pokémon. Bring\n"
	.string "Fighting, Rock or Fire moves. And\l"
	.string "gloves!$"

FourIsland_Gym_EventScript_Statue_Text_0:
# 95 "data/maps/FourIsland_Gym/scripts.pory"
	.string "Four Island Pokémon Gym\p"
	.string "Lorelei's certified Trainers:\n"
	.string "{PLAYER}$"

FourIsland_Gym_EventScript_Statue_Text_1:
# 97 "data/maps/FourIsland_Gym/scripts.pory"
	.string "Four Island Pokémon Gym\p"
	.string "Lorelei's certified Trainers:\n"
	.string "None yet.$"

FourIsland_Gym_EventScript_Counter_Text_0:
# 104 "data/maps/FourIsland_Gym/scripts.pory"
	.string "It's a box with a dial. There's frost on\n"
	.string "everything in this room but the box, and\l"
	.string "the needle's in the red.\p"
	.string "A little plate says “With the\n"
	.string "compliments of Grand Table”.$"

FourIsland_Gym_EventScript_Counter_Text_1:
# 106 "data/maps/FourIsland_Gym/scripts.pory"
	.string "It's a box with a dial. There's frost on\n"
	.string "everything in this room but the box.\p"
	.string "A little plate says “With the\n"
	.string "compliments of Grand Table”.$"

FourIsland_Gym_EventScript_Lorelei_Text_0:
# 120 "data/maps/FourIsland_Gym/scripts.pory"
	.string "Morty's Badge. Then you've been to the\n"
	.string "Memorial Pillar. I take flowers there in\l"
	.string "the spring. Don't tell people.$"

FourIsland_Gym_EventScript_Lorelei_Text_1:
# 122 "data/maps/FourIsland_Gym/scripts.pory"
	.string "I went back down this morning. The\n"
	.string "water in the cave is a degree warmer\l"
	.string "than it was last week. Somebody is\l"
	.string "heating the sea, and I mean to find out\l"
	.string "who.\p"
	.string "Five Island is next. Wrap up your litter\n"
	.string "and take it with you.$"

FourIsland_Gym_EventScript_Defeated_Text_0:
# 133 "data/maps/FourIsland_Gym/scripts.pory"
	.string "{PLAYER} received the Tundra Badge\n"
	.string "from Lorelei!$"

FourIsland_Gym_EventScript_Defeated_Text_1:
# 137 "data/maps/FourIsland_Gym/scripts.pory"
	.string "That is yours. You needn't polish it. It\n"
	.string "looks better with frost on.\p"
	.string "I sat in a chair at the Indigo Plateau\n"
	.string "for years, waiting for people to come to\l"
	.string "me. Very few of them were worth the\l"
	.string "wait. You would have been.\p"
	.string "The Lapras swims up to the harbour now,\n"
	.string "by the way. She lets the children feed\l"
	.string "her. I have asked them to stop, and\l"
	.string "they haven't.$"

FourIsland_Gym_EventScript_Defeated_Text_2:
# 139 "data/maps/FourIsland_Gym/scripts.pory"
	.string "It won't melt. At the rate things are\n"
	.string "going, it may be the only ice here that\l"
	.string "doesn't.$"

FourIsland_Gym_EventScript_Signe_Text_0:
# 164 "data/maps/FourIsland_Gym/scripts.pory"
	.string "Don't spend coal just because you can\n"
	.string "reach a stove. Ask yourself where you'd\l"
	.string "go from there.$"

FourIsland_Gym_EventScript_SigneLit_Text_0:
# 170 "data/maps/FourIsland_Gym/scripts.pory"
	.string "There, that's my stove lit. Don't spend\n"
	.string "coal just because you can reach a\l"
	.string "stove. Ask yourself where you'd go from\l"
	.string "there.$"

FourIsland_Gym_EventScript_Bram_Text_0:
# 185 "data/maps/FourIsland_Gym/scripts.pory"
	.string "The way up to Lorelei's in the middle of\n"
	.string "the far wall, but nobody gets there up\l"
	.string "the middle. Go round by the west side.$"

FourIsland_Gym_EventScript_BramLit_Text_0:
# 191 "data/maps/FourIsland_Gym/scripts.pory"
	.string "Fair's fair, that's my stove lit. The way\n"
	.string "up to Lorelei's in the middle of the far\l"
	.string "wall, but nobody gets there up the\l"
	.string "middle. Go round by the west side.$"

FourIsland_Gym_EventScript_Maren_Text_0:
# 206 "data/maps/FourIsland_Gym/scripts.pory"
	.string "We light ours for nothing, dear. It's\n"
	.string "only the empty ones that cost you. See\l"
	.string "all three of us first, and you'll save\l"
	.string "your coal.$"

FourIsland_Gym_EventScript_MarenLit_Text_0:
# 212 "data/maps/FourIsland_Gym/scripts.pory"
	.string "There you are, dear. We light ours for\n"
	.string "nothing. It's only the empty ones that\l"
	.string "cost you. See all three of us first, and\l"
	.string "you'll save your coal.$"

FourIsland_Gym_EventScript_Rematch_Text_0:
# 231 "data/maps/FourIsland_Gym/scripts.pory"
	.string "Not today. Tomorrow. Bring a coat.$"

FourIsland_Gym_EventScript_Rematch_Text_1:
# 235 "data/maps/FourIsland_Gym/scripts.pory"
	.string "You again. I wondered when you'd come\n"
	.string "back. A battle, then?$"

FourIsland_Gym_EventScript_Rematch_Text_2:
# 237 "data/maps/FourIsland_Gym/scripts.pory"
	.string "As you like. The ice will keep.$"

FourIsland_Gym_EventScript_Rematch_Text_3:
# 241 "data/maps/FourIsland_Gym/scripts.pory"
	.string "Don't expect me to go easy. I never\n"
	.string "have.$"

FourIsland_Gym_EventScript_Rematch_Text_4:
# 245 "data/maps/FourIsland_Gym/scripts.pory"
	.string "Come back tomorrow, if you want\n"
	.string "another. I'll be here. I'm always here.$"

FourIsland_Gym_Text_Intro::
# 144 "data/maps/FourIsland_Gym/scripts.pory"
	.string "You're not shivering. Good. Then you\n"
	.string "counted.\p"
	.string "Most people run at the cold. It doesn't\n"
	.string "care how fast you are. It only cares how\l"
	.string "far you've gone.\p"
	.string "I'm Lorelei. I left the Elite Four to look\n"
	.string "after one cave and one small Gym, and I\l"
	.string "have never regretted it.\p"
	.string "You helped me when you had no need to.\n"
	.string "Don't expect me to go easy on you for\l"
	.string "it.$"

FourIsland_Gym_Text_Defeat::
# 148 "data/maps/FourIsland_Gym/scripts.pory"
	.string "Well. That was rather warm.$"

FourIsland_Gym_Text_SigneIntro::
# 175 "data/maps/FourIsland_Gym/scripts.pory"
	.string "I've stood by a cold stove for two\n"
	.string "hours so that I'd be ready for you.\l"
	.string "Let's make it worth it!$"

FourIsland_Gym_Text_SigneDefeat::
# 179 "data/maps/FourIsland_Gym/scripts.pory"
	.string "At least I've warmed up.$"

FourIsland_Gym_Text_BramIntro::
# 196 "data/maps/FourIsland_Gym/scripts.pory"
	.string "My gran knitted me three jumpers, and\n"
	.string "I'm wearing all of them. I can't lift my\l"
	.string "arms, but I can still battle!$"

FourIsland_Gym_Text_BramDefeat::
# 200 "data/maps/FourIsland_Gym/scripts.pory"
	.string "Now I'm too hot.$"

FourIsland_Gym_Text_MarenIntro::
# 217 "data/maps/FourIsland_Gym/scripts.pory"
	.string "I've swum off this island every morning\n"
	.string "for sixty years. You call this cold?$"

FourIsland_Gym_Text_MarenDefeat::
# 221 "data/maps/FourIsland_Gym/scripts.pory"
	.string "Oh, that did me good.$"

FourIsland_Gym_Text_RematchDefeat::
# 250 "data/maps/FourIsland_Gym/scripts.pory"
	.string "Hm. You've got colder since last time. I\n"
	.string "mean that kindly.$"
