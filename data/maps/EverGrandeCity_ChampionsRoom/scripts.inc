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
	goto_if_set FLAG_IS_CHAMPION, EverGrandeCity_ChampionsRoom_EventScript_Rematch
# 39 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	msgbox EverGrandeCity_ChampionsRoom_Text_IntroSpeech, MSGBOX_DEFAULT
# 40 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	trainerbattle_no_intro TRAINER_HARU_CHAMPION, EverGrandeCity_ChampionsRoom_Text_Defeat
# 41 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
# 42 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	end
# 43 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 44 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_EventScript_Defeated::
# 45 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	playse SE_DOOR
# 46 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	setmetatile 6, 1, METATILE_EliteFour_OpenDoorChampion_Frame, FALSE
# 47 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	setmetatile 6, 2, METATILE_EliteFour_OpenDoorChampion_Opening, FALSE
# 48 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	special DrawWholeMapView
# 49 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	goto_if_set FLAG_IS_CHAMPION, EverGrandeCity_ChampionsRoom_EventScript_RematchPost
# 50 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	msgbox EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech, MSGBOX_DEFAULT
# 51 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_EventScript_ComeWithMe:
# 52 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	closemessage
# 53 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	delay 20
# 54 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	applymovement LOCALID_CHAMPIONS_ROOM_HARU, Common_Movement_WalkInPlaceFasterUp
# 55 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	waitmovement 0
# 56 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	delay 20
# 57 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	applymovement LOCALID_CHAMPIONS_ROOM_HARU, Common_Movement_WalkInPlaceFasterDown
# 58 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	waitmovement 0
# 59 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	msgbox EverGrandeCity_ChampionsRoom_Text_HaruComeWithMe, MSGBOX_DEFAULT
# 60 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	closemessage
# 61 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	delay 30
# 62 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	applymovement LOCALID_CHAMPIONS_ROOM_HARU, EverGrandeCity_ChampionsRoom_Movement_HaruExitStart
# 63 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExitStart
# 64 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	waitmovement 0
# 65 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	delay 20
# 66 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	applymovement LOCALID_CHAMPIONS_ROOM_HARU, EverGrandeCity_ChampionsRoom_Movement_HaruExit
# 67 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	applymovement LOCALID_PLAYER, EverGrandeCity_ChampionsRoom_Movement_PlayerExit
# 68 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	waitmovement 0
# 69 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	setflag FLAG_HIDE_PETALBURG_GYM_GREETER
# 70 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	warp MAP_EVER_GRANDE_CITY_HALL_OF_FAME, 7, 16
# 71 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	waitstate
# 72 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	releaseall
# 73 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	end
# 74 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 75 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_Movement_PlayerExitStart:
# 76 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 77 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 78 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	step_end
# 79 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 80 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_Movement_PlayerExit:
# 81 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 82 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	delay_16
# 83 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 84 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	delay_8
# 85 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	set_invisible
# 86 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	step_end
# 87 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 88 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_Movement_HaruExitStart:
# 89 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 90 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 91 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	step_end
# 92 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 93 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_Movement_HaruExit:
# 94 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	walk_up
# 95 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	delay_8
# 96 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	set_invisible
# 97 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	step_end

# 119 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 120 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_EventScript_Rematch::
# 121 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	msgbox EverGrandeCity_ChampionsRoom_Text_RematchIntro, MSGBOX_DEFAULT
# 122 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	trainerbattle_no_intro TRAINER_HARU_CHAMPION_2, EverGrandeCity_ChampionsRoom_Text_RematchDefeat
# 123 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	goto EverGrandeCity_ChampionsRoom_EventScript_Defeated
# 124 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	end
# 125 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"

# 126 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
EverGrandeCity_ChampionsRoom_EventScript_RematchPost::
# 127 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	msgbox EverGrandeCity_ChampionsRoom_Text_RematchPost, MSGBOX_DEFAULT
# 128 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	goto EverGrandeCity_ChampionsRoom_EventScript_ComeWithMe

EverGrandeCity_ChampionsRoom_Text_IntroSpeech::
# 101 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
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
# 105 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	.string "You've done it, {PLAYER}. Great work,\n"
	.string "Haxorus. We gave them everything we\l"
	.string "had.$"

EverGrandeCity_ChampionsRoom_Text_PostBattleSpeech::
# 109 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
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
# 113 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	.string "Haru: Come with me, {PLAYER}. There's\n"
	.string "a room behind that door that only\l"
	.string "Champions can enter, and it's your turn\l"
	.string "to go in.$"

EverGrandeCity_ChampionsRoom_Text_RematchIntro::
# 131 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	.string "Haru: {PLAYER}! You came back up!\p"
	.string "The title's yours, but I've trained\n"
	.string "every single day since. I'm still looking\l"
	.string "for the ultimate Pokémon.\p"
	.string "Let's look again!$"

EverGrandeCity_ChampionsRoom_Text_RematchDefeat::
# 135 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	.string "Beaten again, and I'm still smiling.\n"
	.string "Great work, Haxorus.$"

EverGrandeCity_ChampionsRoom_Text_RematchPost::
# 139 "data/maps/EverGrandeCity_ChampionsRoom/scripts.pory"
	.string "Haru: You're still the Champion,\n"
	.string "{PLAYER}. I'll keep looking, and you\l"
	.string "keep coming back. Deal?$"
