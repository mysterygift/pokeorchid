MtBatok_Summit_MapScripts::
# 3 "data/maps/MtBatok_Summit/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, MtBatok_Summit_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

MtBatok_Summit_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 4 "data/maps/MtBatok_Summit/scripts.pory"
	setflag FLAG_BATOK_RELAID_SEEN
	return


MtBatok_Summit_EventScript_Meru::
# 13 "data/maps/MtBatok_Summit/scripts.pory"
	lock
# 14 "data/maps/MtBatok_Summit/scripts.pory"
	faceplayer
# 15 "data/maps/MtBatok_Summit/scripts.pory"
	goto_if_set FLAG_RECEIVED_BLACK_BELT_BATOK, MtBatok_Summit_EventScript_Meru_2
# 20 "data/maps/MtBatok_Summit/scripts.pory"
	checktrainerflag TRAINER_MERU_SUMMIT
	goto_if 0, MtBatok_Summit_EventScript_Meru_5
MtBatok_Summit_EventScript_Meru_4:
# 24 "data/maps/MtBatok_Summit/scripts.pory"
	msgbox MtBatok_Summit_EventScript_Meru_Text_2
# 25 "data/maps/MtBatok_Summit/scripts.pory"
	giveitem ITEM_BLACK_BELT
# 26 "data/maps/MtBatok_Summit/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq MtBatok_Summit_EventScript_Meru_8
# 31 "data/maps/MtBatok_Summit/scripts.pory"
	setflag FLAG_RECEIVED_BLACK_BELT_BATOK
# 32 "data/maps/MtBatok_Summit/scripts.pory"
	msgbox MtBatok_Summit_EventScript_Meru_Text_0
# 33 "data/maps/MtBatok_Summit/scripts.pory"
	release
	end

MtBatok_Summit_EventScript_Meru_2:
# 16 "data/maps/MtBatok_Summit/scripts.pory"
	msgbox MtBatok_Summit_EventScript_Meru_Text_0
# 17 "data/maps/MtBatok_Summit/scripts.pory"
	release
	end

MtBatok_Summit_EventScript_Meru_5:
# 21 "data/maps/MtBatok_Summit/scripts.pory"
	msgbox MtBatok_Summit_EventScript_Meru_Text_1
# 22 "data/maps/MtBatok_Summit/scripts.pory"
	trainerbattle_no_intro TRAINER_MERU_SUMMIT, MtBatok_Summit_Text_MeruDefeat
	goto MtBatok_Summit_EventScript_Meru_4

MtBatok_Summit_EventScript_Meru_8:
# 27 "data/maps/MtBatok_Summit/scripts.pory"
	call Common_EventScript_ShowBagIsFull
# 28 "data/maps/MtBatok_Summit/scripts.pory"
	release
	end


MtBatok_Summit_EventScript_Hiker::
# 42 "data/maps/MtBatok_Summit/scripts.pory"
	msgbox MtBatok_Summit_EventScript_Hiker_Text_0, MSGBOX_NPC
	return


MtBatok_Summit_EventScript_Meru_Text_0:
# 16 "data/maps/MtBatok_Summit/scripts.pory"
	.string "See those pools down there? Faber's, all\n"
	.string "in a row.\p"
	.string "I count them from up here every\n"
	.string "morning. Then I run back down for a\l"
	.string "soak.$"

MtBatok_Summit_EventScript_Meru_Text_1:
# 21 "data/maps/MtBatok_Summit/scripts.pory"
	.string "{PLAYER}? You climbed all of Batok?\n"
	.string "Every step?\p"
	.string "This is where I train. Rock Pokémon to\n"
	.string "spar with, and all of Tosa below.\p"
	.string "Up here I use my mountain team. They\n"
	.string "don't go easy. Neither should you!$"

MtBatok_Summit_EventScript_Meru_Text_2:
# 24 "data/maps/MtBatok_Summit/scripts.pory"
	.string "That was a real climb, and a real battle.\p"
	.string "Take this Black Belt. My first teacher\n"
	.string "gave it to me on this very spot.$"

MtBatok_Summit_EventScript_Hiker_Text_0:
# 42 "data/maps/MtBatok_Summit/scripts.pory"
	.string "On a clear day you can see all of Tosa\n"
	.string "from up here.\p"
	.string "Faber's pools, the falls, the port... I\n"
	.string "come up just to look.$"

MtBatok_Summit_Text_MeruDefeat::
# 37 "data/maps/MtBatok_Summit/scripts.pory"
	.string "Ha! The wind was on your side today.$"
