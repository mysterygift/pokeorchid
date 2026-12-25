FaberTown_Gym_MapScripts::
# 8 "data/maps/FaberTown_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, FaberTown_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 14 "data/maps/FaberTown_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE, FaberTown_Gym_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE
# 17 "data/maps/FaberTown_Gym/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, FaberTown_Gym_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

FaberTown_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 9 "data/maps/FaberTown_Gym/scripts.pory"
	compare VAR_FABER_GYM_RING, 1
	goto_if_eq FaberTown_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

FaberTown_Gym_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 10 "data/maps/FaberTown_Gym/scripts.pory"
	setobjectxyperm LOCALID_FABER_GYM_AH_SENG, 8, 7
# 11 "data/maps/FaberTown_Gym/scripts.pory"
	setobjectmovementtype LOCALID_FABER_GYM_AH_SENG, MOVEMENT_TYPE_FACE_DOWN
	return

FaberTown_Gym_MapScripts_MAP_SCRIPT_ON_WARP_INTO_MAP_TABLE:
# 15 "data/maps/FaberTown_Gym/scripts.pory"
	map_script_2 VAR_FABER_GYM_RING, 1, FaberTown_Gym_EventScript_FaceRing
	.2byte 0

FaberTown_Gym_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 18 "data/maps/FaberTown_Gym/scripts.pory"
	map_script_2 VAR_FABER_GYM_RING, 1, FaberTown_Gym_EventScript_Gauntlet
	.2byte 0


FaberTown_Gym_EventScript_FaceRing::
# 23 "data/maps/FaberTown_Gym/scripts.pory"
	turnobject LOCALID_PLAYER, DIR_NORTH
	return


FaberTown_Gym_EventScript_Guide::
# 27 "data/maps/FaberTown_Gym/scripts.pory"
	lock
# 28 "data/maps/FaberTown_Gym/scripts.pory"
	faceplayer
# 29 "data/maps/FaberTown_Gym/scripts.pory"
	goto_if_set FLAG_BADGE02_GET, FaberTown_Gym_EventScript_Guide_2
# 34 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Guide_Text_1
# 35 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Guide_Text_2, MSGBOX_YESNO
# 36 "data/maps/FaberTown_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq FaberTown_Gym_EventScript_Guide_5
# 41 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Guide_Text_4
# 42 "data/maps/FaberTown_Gym/scripts.pory"
	closemessage
# 43 "data/maps/FaberTown_Gym/scripts.pory"
	cleartrainerflag TRAINER_AH_SENG
# 44 "data/maps/FaberTown_Gym/scripts.pory"
	cleartrainerflag TRAINER_NURUL
# 45 "data/maps/FaberTown_Gym/scripts.pory"
	cleartrainerflag TRAINER_KITTISAK
# 46 "data/maps/FaberTown_Gym/scripts.pory"
	cleartrainerflag TRAINER_LEADER_MERU
# 47 "data/maps/FaberTown_Gym/scripts.pory"
	setvar VAR_FABER_GYM_RING, 1
# 48 "data/maps/FaberTown_Gym/scripts.pory"
	warpsilent MAP_FABER_TOWN_GYM, 6, 9
# 49 "data/maps/FaberTown_Gym/scripts.pory"
	waitstate
# 50 "data/maps/FaberTown_Gym/scripts.pory"
	release
	end

FaberTown_Gym_EventScript_Guide_2:
# 30 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Guide_Text_0
# 31 "data/maps/FaberTown_Gym/scripts.pory"
	release
	end

FaberTown_Gym_EventScript_Guide_5:
# 37 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Guide_Text_3
# 38 "data/maps/FaberTown_Gym/scripts.pory"
	release
	end


FaberTown_Gym_EventScript_Gauntlet::
# 56 "data/maps/FaberTown_Gym/scripts.pory"
	lockall
# 57 "data/maps/FaberTown_Gym/scripts.pory"
	setvar VAR_FABER_GYM_RING, 0
# 58 "data/maps/FaberTown_Gym/scripts.pory"
	setvar VAR_NO_BAG_USE, 1
# 59 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Gauntlet_Text_0
# 60 "data/maps/FaberTown_Gym/scripts.pory"
	closemessage
# 61 "data/maps/FaberTown_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_AH_SENG, FaberTown_Gym_Text_AhSengDefeat
# 62 "data/maps/FaberTown_Gym/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 63 "data/maps/FaberTown_Gym/scripts.pory"
	setobjectxy LOCALID_FABER_GYM_AH_SENG, 1, 5
# 64 "data/maps/FaberTown_Gym/scripts.pory"
	turnobject LOCALID_FABER_GYM_AH_SENG, DIR_EAST
# 65 "data/maps/FaberTown_Gym/scripts.pory"
	setobjectxy LOCALID_FABER_GYM_NURUL, 8, 7
# 66 "data/maps/FaberTown_Gym/scripts.pory"
	turnobject LOCALID_FABER_GYM_NURUL, DIR_SOUTH
# 67 "data/maps/FaberTown_Gym/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 68 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Gauntlet_Text_1
# 69 "data/maps/FaberTown_Gym/scripts.pory"
	closemessage
# 70 "data/maps/FaberTown_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_NURUL, FaberTown_Gym_Text_NurulDefeat
# 71 "data/maps/FaberTown_Gym/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 72 "data/maps/FaberTown_Gym/scripts.pory"
	setobjectxy LOCALID_FABER_GYM_NURUL, 1, 7
# 73 "data/maps/FaberTown_Gym/scripts.pory"
	turnobject LOCALID_FABER_GYM_NURUL, DIR_EAST
# 74 "data/maps/FaberTown_Gym/scripts.pory"
	setobjectxy LOCALID_FABER_GYM_KITTISAK, 8, 7
# 75 "data/maps/FaberTown_Gym/scripts.pory"
	turnobject LOCALID_FABER_GYM_KITTISAK, DIR_SOUTH
# 76 "data/maps/FaberTown_Gym/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 77 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Gauntlet_Text_2
# 78 "data/maps/FaberTown_Gym/scripts.pory"
	closemessage
# 79 "data/maps/FaberTown_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_KITTISAK, FaberTown_Gym_Text_KittisakDefeat
# 80 "data/maps/FaberTown_Gym/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
# 81 "data/maps/FaberTown_Gym/scripts.pory"
	setobjectxy LOCALID_FABER_GYM_KITTISAK, 1, 9
# 82 "data/maps/FaberTown_Gym/scripts.pory"
	turnobject LOCALID_FABER_GYM_KITTISAK, DIR_EAST
# 83 "data/maps/FaberTown_Gym/scripts.pory"
	setobjectxy LOCALID_FABER_GYM_MERU, 7, 6
# 84 "data/maps/FaberTown_Gym/scripts.pory"
	turnobject LOCALID_FABER_GYM_MERU, DIR_SOUTH
# 85 "data/maps/FaberTown_Gym/scripts.pory"
	applymovement LOCALID_PLAYER, FaberTown_Gym_Movement_ToCentre
# 86 "data/maps/FaberTown_Gym/scripts.pory"
	waitmovement 0
# 87 "data/maps/FaberTown_Gym/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
# 88 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_Text_TitleFight
# 89 "data/maps/FaberTown_Gym/scripts.pory"
	closemessage
# 90 "data/maps/FaberTown_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_MERU, FaberTown_Gym_Text_MeruDefeat
# 91 "data/maps/FaberTown_Gym/scripts.pory"
	setvar VAR_NO_BAG_USE, 0
# 92 "data/maps/FaberTown_Gym/scripts.pory"
	call FaberTown_Gym_EventScript_Defeated
# 93 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_Text_MeruPost
# 94 "data/maps/FaberTown_Gym/scripts.pory"
	closemessage
# 95 "data/maps/FaberTown_Gym/scripts.pory"
	warpsilent MAP_FABER_TOWN_GYM, 7, 12
# 96 "data/maps/FaberTown_Gym/scripts.pory"
	waitstate
# 97 "data/maps/FaberTown_Gym/scripts.pory"
	releaseall
	end


# 101 "data/maps/FaberTown_Gym/scripts.pory"
FaberTown_Gym_Movement_ToCentre:
# 102 "data/maps/FaberTown_Gym/scripts.pory"
	walk_right
# 103 "data/maps/FaberTown_Gym/scripts.pory"
	face_up
	step_end

FaberTown_Gym_EventScript_Defeated::
# 107 "data/maps/FaberTown_Gym/scripts.pory"
	setflag FLAG_BADGE02_GET
# 108 "data/maps/FaberTown_Gym/scripts.pory"
	setvar VAR_0x8008, 2
# 109 "data/maps/FaberTown_Gym/scripts.pory"
	call Common_EventScript_SetGymTrainers
# 110 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Defeated_Text_0
	return


FaberTown_Gym_EventScript_Meru::
# 115 "data/maps/FaberTown_Gym/scripts.pory"
	goto_if_set FLAG_IS_CHAMPION, FaberTown_Gym_EventScript_Meru_3
FaberTown_Gym_EventScript_Meru_1:
# 118 "data/maps/FaberTown_Gym/scripts.pory"
	lock
# 119 "data/maps/FaberTown_Gym/scripts.pory"
	faceplayer
# 120 "data/maps/FaberTown_Gym/scripts.pory"
	goto_if_set FLAG_BADGE02_GET, FaberTown_Gym_EventScript_Meru_7
# 123 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Meru_Text_0
FaberTown_Gym_EventScript_Meru_6:
# 125 "data/maps/FaberTown_Gym/scripts.pory"
	release
	return

FaberTown_Gym_EventScript_Meru_2:
# 116 "data/maps/FaberTown_Gym/scripts.pory"
	goto FaberTown_Gym_EventScript_Rematch
	goto FaberTown_Gym_EventScript_Meru_1

FaberTown_Gym_EventScript_Meru_3:
# 115 "data/maps/FaberTown_Gym/scripts.pory"
	goto_if_set FLAG_BADGE02_GET, FaberTown_Gym_EventScript_Meru_2
	goto FaberTown_Gym_EventScript_Meru_1

FaberTown_Gym_EventScript_Meru_7:
# 121 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_Text_MeruPost
	goto FaberTown_Gym_EventScript_Meru_6


FaberTown_Gym_EventScript_AhSeng::
# 129 "data/maps/FaberTown_Gym/scripts.pory"
	lock
# 130 "data/maps/FaberTown_Gym/scripts.pory"
	faceplayer
# 131 "data/maps/FaberTown_Gym/scripts.pory"
	goto_if_set FLAG_BADGE02_GET, FaberTown_Gym_EventScript_AhSeng_2
# 134 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_AhSeng_Text_1
FaberTown_Gym_EventScript_AhSeng_1:
# 136 "data/maps/FaberTown_Gym/scripts.pory"
	release
	return

FaberTown_Gym_EventScript_AhSeng_2:
# 132 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_AhSeng_Text_0
	goto FaberTown_Gym_EventScript_AhSeng_1


FaberTown_Gym_EventScript_Nurul::
# 140 "data/maps/FaberTown_Gym/scripts.pory"
	lock
# 141 "data/maps/FaberTown_Gym/scripts.pory"
	faceplayer
# 142 "data/maps/FaberTown_Gym/scripts.pory"
	goto_if_set FLAG_BADGE02_GET, FaberTown_Gym_EventScript_Nurul_2
# 145 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Nurul_Text_1
FaberTown_Gym_EventScript_Nurul_1:
# 147 "data/maps/FaberTown_Gym/scripts.pory"
	release
	return

FaberTown_Gym_EventScript_Nurul_2:
# 143 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Nurul_Text_0
	goto FaberTown_Gym_EventScript_Nurul_1


FaberTown_Gym_EventScript_Kittisak::
# 151 "data/maps/FaberTown_Gym/scripts.pory"
	lock
# 152 "data/maps/FaberTown_Gym/scripts.pory"
	faceplayer
# 153 "data/maps/FaberTown_Gym/scripts.pory"
	goto_if_set FLAG_BADGE02_GET, FaberTown_Gym_EventScript_Kittisak_2
# 156 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Kittisak_Text_1
FaberTown_Gym_EventScript_Kittisak_1:
# 158 "data/maps/FaberTown_Gym/scripts.pory"
	release
	return

FaberTown_Gym_EventScript_Kittisak_2:
# 154 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Kittisak_Text_0
	goto FaberTown_Gym_EventScript_Kittisak_1


FaberTown_Gym_EventScript_Plaque::
# 162 "data/maps/FaberTown_Gym/scripts.pory"
	goto_if_set FLAG_BADGE02_GET, FaberTown_Gym_EventScript_Plaque_1
# 165 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Plaque_Text_1, MSGBOX_SIGN
	return

FaberTown_Gym_EventScript_Plaque_1:
# 163 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Plaque_Text_0, MSGBOX_SIGN
	return


FaberTown_Gym_EventScript_Rematch::
# 196 "data/maps/FaberTown_Gym/scripts.pory"
	lock
# 197 "data/maps/FaberTown_Gym/scripts.pory"
	faceplayer
# 198 "data/maps/FaberTown_Gym/scripts.pory"
	goto_if_set FLAG_DAILY_REMATCH_MERU, FaberTown_Gym_EventScript_Rematch_2
# 203 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Rematch_Text_1, MSGBOX_YESNO
# 204 "data/maps/FaberTown_Gym/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq FaberTown_Gym_EventScript_Rematch_5
# 209 "data/maps/FaberTown_Gym/scripts.pory"
	closemessage
# 210 "data/maps/FaberTown_Gym/scripts.pory"
	trainerbattle_no_intro TRAINER_LEADER_MERU_2, FaberTown_Gym_Text_RematchDefeat
# 211 "data/maps/FaberTown_Gym/scripts.pory"
	setflag FLAG_DAILY_REMATCH_MERU
# 212 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Rematch_Text_3
# 213 "data/maps/FaberTown_Gym/scripts.pory"
	release
	end

FaberTown_Gym_EventScript_Rematch_2:
# 199 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Rematch_Text_0
# 200 "data/maps/FaberTown_Gym/scripts.pory"
	release
	end

FaberTown_Gym_EventScript_Rematch_5:
# 205 "data/maps/FaberTown_Gym/scripts.pory"
	msgbox FaberTown_Gym_EventScript_Rematch_Text_2
# 206 "data/maps/FaberTown_Gym/scripts.pory"
	release
	end


FaberTown_Gym_EventScript_Guide_Text_0:
# 30 "data/maps/FaberTown_Gym/scripts.pory"
	.string "The Title Fight's yours, champ! Meru\n"
	.string "hasn't lost one in this ring in years.$"

FaberTown_Gym_EventScript_Guide_Text_1:
# 34 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Hey, Challenger! Meru only fights those\n"
	.string "who make it through three rounds in his\l"
	.string "ring.\p"
	.string "Ah Seng kicks, Nurul punches, and\n"
	.string "Kittisak hits you three times before\l"
	.string "you see it coming.\p"
	.string "They're all Fighting types. Flying and\n"
	.string "Psychic moves land hardest!$"

FaberTown_Gym_EventScript_Guide_Text_2:
# 35 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Three fighters, back to back. No healing\n"
	.string "and no items between rounds. Step in?$"

FaberTown_Gym_EventScript_Guide_Text_3:
# 37 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Warm up on the mat, then come and see\n"
	.string "me.$"

FaberTown_Gym_EventScript_Guide_Text_4:
# 41 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Then glove up! Into the ring!$"

FaberTown_Gym_EventScript_Gauntlet_Text_0:
# 59 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Round 1!\p"
	.string "Ah Seng: Heh. Watch the legs, kid.\n"
	.string "Everyone forgets the legs.$"

FaberTown_Gym_EventScript_Gauntlet_Text_1:
# 68 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Round 2!\p"
	.string "Nurul: No time to catch your breath.\n"
	.string "Hands up!$"

FaberTown_Gym_EventScript_Gauntlet_Text_2:
# 77 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Round 3!\p"
	.string "Kittisak: One, two, three. You won't see\n"
	.string "the third one coming.$"

FaberTown_Gym_EventScript_Defeated_Text_0:
# 110 "data/maps/FaberTown_Gym/scripts.pory"
	.string "{PLAYER} received the Triumph Badge!$"

FaberTown_Gym_EventScript_Meru_Text_0:
# 123 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Meru: You want the Title Fight? Then\n"
	.string "earn it.\p"
	.string "Three rounds in my ring. Talk to the\n"
	.string "Guide when you're ready.$"

FaberTown_Gym_EventScript_AhSeng_Text_0:
# 132 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Ah Seng: Forty years of kicks, and you\n"
	.string "walked through them. Not bad.$"

FaberTown_Gym_EventScript_AhSeng_Text_1:
# 134 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Ah Seng: I'm Round 1. Don't waste all\n"
	.string "your best moves on an old man, eh?$"

FaberTown_Gym_EventScript_Nurul_Text_0:
# 143 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Nurul: You took every punch I threw and\n"
	.string "kept coming. That's heart.$"

FaberTown_Gym_EventScript_Nurul_Text_1:
# 145 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Nurul: Round 2's mine. By then you'll be\n"
	.string "tired, and I'll be fresh.$"

FaberTown_Gym_EventScript_Kittisak_Text_0:
# 154 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Kittisak: Three hits, three rounds, one\n"
	.string "champion. Come back and spar any time.$"

FaberTown_Gym_EventScript_Kittisak_Text_1:
# 156 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Kittisak: I'm the last one before Meru.\n"
	.string "Most challengers don't make it past me.$"

FaberTown_Gym_EventScript_Plaque_Text_0:
# 163 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Faber Town Pokémon Gym\p"
	.string "Meru's certified Trainers:\n"
	.string "{PLAYER}$"

FaberTown_Gym_EventScript_Plaque_Text_1:
# 165 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Faber Town Pokémon Gym\p"
	.string "Meru's certified Trainers:\n"
	.string "None yet.$"

FaberTown_Gym_EventScript_Rematch_Text_0:
# 199 "data/maps/FaberTown_Gym/scripts.pory"
	.string "One fight a day. Even I have to ice my\n"
	.string "shins. Tomorrow!$"

FaberTown_Gym_EventScript_Rematch_Text_1:
# 203 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Meru: No rounds this time, Champion.\n"
	.string "Straight to the Title Fight. Gloves on?$"

FaberTown_Gym_EventScript_Rematch_Text_2:
# 205 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Then go and skip some rope. I'll be here.$"

FaberTown_Gym_EventScript_Rematch_Text_3:
# 212 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Same time tomorrow. I'll be fitter. You'd\n"
	.string "better be too.$"

FaberTown_Gym_Text_AhSengDefeat::
# 169 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Aiyah! My knees aren't what they were.$"

FaberTown_Gym_Text_NurulDefeat::
# 173 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Hah… you've got a chin on you!$"

FaberTown_Gym_Text_KittisakDefeat::
# 177 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Three hits… and you're still standing?$"

FaberTown_Gym_Text_TitleFight::
# 181 "data/maps/FaberTown_Gym/scripts.pory"
	.string "The Title Fight!\p"
	.string "Meru: Three rounds and still on your\n"
	.string "feet. Good.\p"
	.string "Now it's my turn. Touch fists, and give\n"
	.string "me everything you've got left!$"

FaberTown_Gym_Text_MeruDefeat::
# 185 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Hah! That's a knockout! The belt is\n"
	.string "yours!$"

FaberTown_Gym_Text_MeruPost::
# 189 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Meru: Strength isn't one big hit. It's\n"
	.string "getting back up, round after round.$"

FaberTown_Gym_Text_RematchDefeat::
# 217 "data/maps/FaberTown_Gym/scripts.pory"
	.string "Down again! And I got up slower.$"
