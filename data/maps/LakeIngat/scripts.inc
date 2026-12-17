LakeIngat_MapScripts::
	.byte 0


LakeIngat_EventScript_Visitor::
# 4 "data/maps/LakeIngat/scripts.pory"
	lock
# 5 "data/maps/LakeIngat/scripts.pory"
	faceplayer
# 6 "data/maps/LakeIngat/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, LakeIngat_EventScript_Visitor_2
# 9 "data/maps/LakeIngat/scripts.pory"
	msgbox LakeIngat_EventScript_Visitor_Text_1
LakeIngat_EventScript_Visitor_1:
# 11 "data/maps/LakeIngat/scripts.pory"
	release
	return

LakeIngat_EventScript_Visitor_2:
# 7 "data/maps/LakeIngat/scripts.pory"
	msgbox LakeIngat_EventScript_Visitor_Text_0
	goto LakeIngat_EventScript_Visitor_1


LakeIngat_EventScript_Visitor_Text_0:
# 7 "data/maps/LakeIngat/scripts.pory"
	.string "Margit! That was the dog's name! Sixty\n"
	.string "years, Outsider, and it came back to me\l"
	.string "this morning, with the sun.\p"
	.string "Don't look whatever's in that cave in\n"
	.string "the eyes. It keeps them shut. That's\l"
	.string "out of kindness, I think.$"

LakeIngat_EventScript_Visitor_Text_1:
# 9 "data/maps/LakeIngat/scripts.pory"
	.string "Ah… Who are you? I came here to\n"
	.string "remember something, Outsider. My\l"
	.string "grandfather used to bring me. He said\l"
	.string "the lake keeps what we drop in it.\p"
	.string "Some nights there's a light under the\n"
	.string "island. It never comes out.$"
