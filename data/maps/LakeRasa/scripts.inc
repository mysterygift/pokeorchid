LakeRasa_MapScripts::
	.byte 0


LakeRasa_EventScript_Visitor::
# 4 "data/maps/LakeRasa/scripts.pory"
	lock
# 5 "data/maps/LakeRasa/scripts.pory"
	faceplayer
# 6 "data/maps/LakeRasa/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, LakeRasa_EventScript_Visitor_2
# 9 "data/maps/LakeRasa/scripts.pory"
	msgbox LakeRasa_EventScript_Visitor_Text_1
LakeRasa_EventScript_Visitor_1:
# 11 "data/maps/LakeRasa/scripts.pory"
	release
	return

LakeRasa_EventScript_Visitor_2:
# 7 "data/maps/LakeRasa/scripts.pory"
	msgbox LakeRasa_EventScript_Visitor_Text_0
	goto LakeRasa_EventScript_Visitor_1


LakeRasa_EventScript_ToUbe::
# 16 "data/maps/LakeRasa/scripts.pory"
	lockall
# 17 "data/maps/LakeRasa/scripts.pory"
	warp MAP_UBE_CITY, 1, 13
# 18 "data/maps/LakeRasa/scripts.pory"
	waitstate
# 19 "data/maps/LakeRasa/scripts.pory"
	releaseall
	return


LakeRasa_EventScript_Visitor_Text_0:
# 7 "data/maps/LakeRasa/scripts.pory"
	.string "It woke up! I was crying, and laughing,\n"
	.string "and I didn't know why, and then it went\l"
	.string "over the water, small and pink, and\l"
	.string "looked at me.\p"
	.string "I'm going home to Ube now. I've got to\n"
	.string "tell my sister I'm sorry.$"

LakeRasa_EventScript_Visitor_Text_1:
# 9 "data/maps/LakeRasa/scripts.pory"
	.string "Listen, Outsider. No, not with your ears.\n"
	.string "I was miserable when I got here. I'd\l"
	.string "walked out on my sister. Then I sat down\l"
	.string "by the water, and I was sorry, all at\l"
	.string "once.\p"
	.string "I don't know what's in that cave. It was\n"
	.string "asleep when I looked.$"
