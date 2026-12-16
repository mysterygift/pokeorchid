# 1 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 2 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_MapScripts::
# 3 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, EverGrandeCity_ChampionsRoom_OnWarp
# 4 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, EverGrandeCity_ChampionsRoom_OnFrame
# 5 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	.byte 0
# 6 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 7 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_OnWarp:
# 8 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_ChampionsRoom_EventScript_PlayerTurnNorth
# 9 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	.2byte 0
# 10 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 11 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_EventScript_PlayerTurnNorth::
# 12 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
# 13 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	end
# 14 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 15 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_OnFrame:
# 16 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	map_script_2 VAR_TEMP_1, 0, EverGrandeCity_ChampionsRoom_EventScript_EnterRoom
# 17 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	.2byte 0
# 18 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 19 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_EventScript_EnterRoom::
# 20 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	lockall
# 21 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	applymovement LOCALID_PLAYER, Common_Movement_WalkUp4
# 22 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	waitmovement 0
# 23 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	delay 40
# 24 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerApproachHaru
# 25 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	waitmovement 0
# 26 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	setvar VAR_TEMP_1, 1
# 27 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	goto EverGrandeCity_ChampionsRoom_EventScript_Haru
# 28 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	releaseall
# 29 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	end
# 30 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 31 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_Movement_PlayerApproachHaru:
# 32 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 33 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 34 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	step_end
# 35 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 36 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_EventScript_Haru::
# 37 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	playbgm MUS_ENCOUNTER_CHAMPION, FALSE
# 38 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	msgbox EverGrandeCity_ChampionsRoom_Text_IntroSpeech, MSGBOX_DEFAULT
# 39 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	trainerbattle_no_intro TRAINER_HARU_CHAMPION, EverGrandeCity_ChampionsRoom_Text_Defeat
# 40 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
# 41 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	end
# 42 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 43 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_EventScript_Defeated::
# 44 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	playse SE_DOOR
# 45 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	setmetatile 6, 1, METATILE_EliteFour_OpenDoorChampion_Frame, FALSE
# 46 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	setmetatile 6, 2, METATILE_EliteFour_OpenDoorChampion_Opening, FALSE
# 47 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	special DrawWholeMapView
# 48 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	msgbox EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
# 49 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	closemessage
# 50 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	delay 20
# 51 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	applymovement LOCALID_CHAMPIONS_ROOM_HARU, Common_Movement_WalkInPlaceFasterUp
# 52 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	waitmovement 0
# 53 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	delay 20
# 54 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	applymovement LOCALID_CHAMPIONS_ROOM_HARU, Common_Movement_WalkInPlaceFasterDown
# 55 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	waitmovement 0
# 56 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	msgbox EverGrandeCity_ChampionsRoom_Text_HaruComeWithMe, MSGBOX_DEFAULT
# 57 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	closemessage
# 58 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	delay 30
# 59 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	applymovement LOCALID_CHAMPIONS_ROOM_HARU, EverGrandeCity_ChampionsRoom_Movement_HaruExitStart
# 60 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExitStart
# 61 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	waitmovement 0
# 62 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	delay 20
# 63 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	applymovement LOCALID_CHAMPIONS_ROOM_HARU, EverGrandeCity_ChampionsRoom_Movement_HaruExit
# 64 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExit
# 65 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	waitmovement 0
# 66 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	setflag FLAG_HIDE_PETALBURG_GYM_GREETER
# 67 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	warp MAP_EVER_GRANDE_CITY_HALL_OF_FAME, 7, 16
# 68 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	waitstate
# 69 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	releaseall
# 70 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	end
# 71 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 72 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_Movement_PlayerExitStart:
# 73 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 74 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 75 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	step_end
# 76 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 77 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_Movement_PlayerExit:
# 78 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 79 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	delay_16
# 80 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 81 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	delay_8
# 82 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	set_invisible
# 83 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	step_end
# 84 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 85 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_Movement_HaruExitStart:
# 86 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 87 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 88 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	step_end
# 89 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 90 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_Movement_HaruExit:
# 91 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 92 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	delay_8
# 93 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	set_invisible
# 94 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	step_end

EverGrandeCity_ChampionsRoom_Text_IntroSpeech::
# 98 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	.string "Haru: There you are, {PLAYER}! I was\n"
	.string "starting to think that you'd stopped to\l"
	.string "admire the garden.\p"
	.string "You look surprised. I told you that I'd\n"
	.string "see you around, didn't I?\p"
	.string "I came to Tosa to find the ultimate\n"
	.string "Pokémon. I've looked in every cave and\l"
	.string "on every island, and people kept telling\l"
	.string "me to look up here instead.\p"
	.string "So I climbed the hill, and I beat all four\n"
	.string "of them, and then they asked me to\l"
	.string "stay.\p"
	.string "I still haven't found what I'm looking\n"
	.string "for. But do you remember what I said to\l"
	.string "you at the station, when Axew was small\l"
	.string "enough to fit in my bag?\p"
	.string "What's the ultimate Pokémon? Let's find\n"
	.string "out!$"

EverGrandeCity_ChampionsRoom_Text_Defeat::
# 102 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	.string "You've done it, {PLAYER}. Great work,\n"
	.string "Haxorus. We gave them everything we\l"
	.string "had.$"

EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech::
# 106 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	.string "Haru: I've thought about losing up here\n"
	.string "every single day, and I never once\l"
	.string "imagined that I'd be smiling.\p"
	.string "When we met at Tosa Port Station, you\n"
	.string "and your Pokémon were only just\l"
	.string "getting to know each other. Look at you\l"
	.string "all now.\p"
	.string "I think I've been asking the wrong\n"
	.string "question. It was never only about the\l"
	.string "Pokémon.$"

EverGrandeCity_ChampionsRoom_Text_HaruComeWithMe::
# 110 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	.string "Haru: Come with me, {PLAYER}. There's\n"
	.string "a room behind that door that only\l"
	.string "Champions can enter, and it's your turn\l"
	.string "to go in.$"
