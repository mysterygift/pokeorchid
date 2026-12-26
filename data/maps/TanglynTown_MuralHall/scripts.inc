TanglynTown_MuralHall_MapScripts::
	.byte 0


TanglynTown_MuralHall_EventScript_Mural1::
# 5 "data/maps/TanglynTown_MuralHall/scripts.pory"
	lockall
# 6 "data/maps/TanglynTown_MuralHall/scripts.pory"
	msgbox TanglynTown_MuralHall_EventScript_Mural1_Text_0
# 7 "data/maps/TanglynTown_MuralHall/scripts.pory"
	setflag FLAG_TEMP_1
# 8 "data/maps/TanglynTown_MuralHall/scripts.pory"
	goto TanglynTown_MuralHall_EventScript_SeenAll
	return


TanglynTown_MuralHall_EventScript_Mural2::
# 12 "data/maps/TanglynTown_MuralHall/scripts.pory"
	lockall
# 13 "data/maps/TanglynTown_MuralHall/scripts.pory"
	msgbox TanglynTown_MuralHall_EventScript_Mural2_Text_0
# 14 "data/maps/TanglynTown_MuralHall/scripts.pory"
	setflag FLAG_TEMP_2
# 15 "data/maps/TanglynTown_MuralHall/scripts.pory"
	goto TanglynTown_MuralHall_EventScript_SeenAll
	return


TanglynTown_MuralHall_EventScript_Mural3::
# 19 "data/maps/TanglynTown_MuralHall/scripts.pory"
	lockall
# 20 "data/maps/TanglynTown_MuralHall/scripts.pory"
	msgbox TanglynTown_MuralHall_EventScript_Mural3_Text_0
# 21 "data/maps/TanglynTown_MuralHall/scripts.pory"
	setflag FLAG_TEMP_3
# 22 "data/maps/TanglynTown_MuralHall/scripts.pory"
	goto TanglynTown_MuralHall_EventScript_SeenAll
	return


TanglynTown_MuralHall_EventScript_Mural4::
# 26 "data/maps/TanglynTown_MuralHall/scripts.pory"
	lockall
# 27 "data/maps/TanglynTown_MuralHall/scripts.pory"
	msgbox TanglynTown_MuralHall_EventScript_Mural4_Text_0
# 28 "data/maps/TanglynTown_MuralHall/scripts.pory"
	setflag FLAG_TEMP_4
# 29 "data/maps/TanglynTown_MuralHall/scripts.pory"
	goto TanglynTown_MuralHall_EventScript_SeenAll
	return


TanglynTown_MuralHall_EventScript_Mural5::
# 33 "data/maps/TanglynTown_MuralHall/scripts.pory"
	lockall
# 34 "data/maps/TanglynTown_MuralHall/scripts.pory"
	msgbox TanglynTown_MuralHall_EventScript_Mural5_Text_0
# 35 "data/maps/TanglynTown_MuralHall/scripts.pory"
	setflag FLAG_TEMP_5
# 36 "data/maps/TanglynTown_MuralHall/scripts.pory"
	goto TanglynTown_MuralHall_EventScript_SeenAll
	return


TanglynTown_MuralHall_EventScript_SeenAll::
# 41 "data/maps/TanglynTown_MuralHall/scripts.pory"
	goto_if_unset FLAG_TIKSI_SAW_MURALS, TanglynTown_MuralHall_EventScript_SeenAll_4
TanglynTown_MuralHall_EventScript_SeenAll_1:
# 49 "data/maps/TanglynTown_MuralHall/scripts.pory"
	closemessage
# 50 "data/maps/TanglynTown_MuralHall/scripts.pory"
	releaseall
	end

TanglynTown_MuralHall_EventScript_SeenAll_2:
# 42 "data/maps/TanglynTown_MuralHall/scripts.pory"
	closemessage
# 43 "data/maps/TanglynTown_MuralHall/scripts.pory"
	delay 40
# 44 "data/maps/TanglynTown_MuralHall/scripts.pory"
	playse SE_M_GUST2
# 45 "data/maps/TanglynTown_MuralHall/scripts.pory"
	delay 100
# 46 "data/maps/TanglynTown_MuralHall/scripts.pory"
	msgbox TanglynTown_MuralHall_EventScript_SeenAll_Text_0
# 47 "data/maps/TanglynTown_MuralHall/scripts.pory"
	setflag FLAG_TIKSI_SAW_MURALS
	goto TanglynTown_MuralHall_EventScript_SeenAll_1

TanglynTown_MuralHall_EventScript_SeenAll_3:
# 41 "data/maps/TanglynTown_MuralHall/scripts.pory"
	goto_if_set FLAG_TEMP_2, TanglynTown_MuralHall_EventScript_SeenAll_8
	goto TanglynTown_MuralHall_EventScript_SeenAll_1

TanglynTown_MuralHall_EventScript_SeenAll_4:
# 41 "data/maps/TanglynTown_MuralHall/scripts.pory"
	goto_if_set FLAG_TEMP_1, TanglynTown_MuralHall_EventScript_SeenAll_3
	goto TanglynTown_MuralHall_EventScript_SeenAll_1

TanglynTown_MuralHall_EventScript_SeenAll_7:
# 41 "data/maps/TanglynTown_MuralHall/scripts.pory"
	goto_if_set FLAG_TEMP_4, TanglynTown_MuralHall_EventScript_SeenAll_11
	goto TanglynTown_MuralHall_EventScript_SeenAll_1

TanglynTown_MuralHall_EventScript_SeenAll_8:
# 41 "data/maps/TanglynTown_MuralHall/scripts.pory"
	goto_if_set FLAG_TEMP_3, TanglynTown_MuralHall_EventScript_SeenAll_7
	goto TanglynTown_MuralHall_EventScript_SeenAll_1

TanglynTown_MuralHall_EventScript_SeenAll_11:
# 41 "data/maps/TanglynTown_MuralHall/scripts.pory"
	goto_if_set FLAG_TEMP_5, TanglynTown_MuralHall_EventScript_SeenAll_2
	goto TanglynTown_MuralHall_EventScript_SeenAll_1


TanglynTown_MuralHall_EventScript_Mural6::
# 56 "data/maps/TanglynTown_MuralHall/scripts.pory"
	lockall
# 57 "data/maps/TanglynTown_MuralHall/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, TanglynTown_MuralHall_EventScript_Mural6_2
# 60 "data/maps/TanglynTown_MuralHall/scripts.pory"
	msgbox TanglynTown_MuralHall_EventScript_Mural6_Text_1
TanglynTown_MuralHall_EventScript_Mural6_1:
# 62 "data/maps/TanglynTown_MuralHall/scripts.pory"
	releaseall
	return

TanglynTown_MuralHall_EventScript_Mural6_2:
# 58 "data/maps/TanglynTown_MuralHall/scripts.pory"
	msgbox TanglynTown_MuralHall_EventScript_Mural6_Text_0
	goto TanglynTown_MuralHall_EventScript_Mural6_1


TanglynTown_MuralHall_EventScript_Maren::
# 66 "data/maps/TanglynTown_MuralHall/scripts.pory"
	lock
# 67 "data/maps/TanglynTown_MuralHall/scripts.pory"
	faceplayer
# 68 "data/maps/TanglynTown_MuralHall/scripts.pory"
	msgbox TanglynTown_MuralHall_EventScript_Maren_Text_0
# 69 "data/maps/TanglynTown_MuralHall/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, TanglynTown_MuralHall_EventScript_Maren_2
# 72 "data/maps/TanglynTown_MuralHall/scripts.pory"
	msgbox TanglynTown_MuralHall_EventScript_Maren_Text_2
# 73 "data/maps/TanglynTown_MuralHall/scripts.pory"
	goto_if_unset FLAG_TIKSI_SAW_MURALS, TanglynTown_MuralHall_EventScript_Maren_5
TanglynTown_MuralHall_EventScript_Maren_1:
# 77 "data/maps/TanglynTown_MuralHall/scripts.pory"
	release
	return

TanglynTown_MuralHall_EventScript_Maren_2:
# 70 "data/maps/TanglynTown_MuralHall/scripts.pory"
	msgbox TanglynTown_MuralHall_EventScript_Maren_Text_1
	goto TanglynTown_MuralHall_EventScript_Maren_1

TanglynTown_MuralHall_EventScript_Maren_5:
# 74 "data/maps/TanglynTown_MuralHall/scripts.pory"
	msgbox TanglynTown_MuralHall_EventScript_Maren_Text_3
	goto TanglynTown_MuralHall_EventScript_Maren_1


TanglynTown_MuralHall_EventScript_Girl::
# 81 "data/maps/TanglynTown_MuralHall/scripts.pory"
	msgbox TanglynTown_MuralHall_EventScript_Girl_Text_0, MSGBOX_NPC
	return


TanglynTown_MuralHall_EventScript_Mural1_Text_0:
# 6 "data/maps/TanglynTown_MuralHall/scripts.pory"
	.string "The thunder giant. Its arms are\n"
	.string "lightning, and they never touch its\l"
	.string "body.\p"
	.string "People are carrying a crystal between\n"
	.string "them. Behind them, a mountain is shut\l"
	.string "like a door.$"

TanglynTown_MuralHall_EventScript_Mural2_Text_0:
# 13 "data/maps/TanglynTown_MuralHall/scripts.pory"
	.string "The steel giant. Seven marks for seven\n"
	.string "eyes.\p"
	.string "The painter has drawn iron stones all\n"
	.string "round it, leaning in, as if they were\l"
	.string "listening.$"

TanglynTown_MuralHall_EventScript_Mural3_Text_0:
# 20 "data/maps/TanglynTown_MuralHall/scripts.pory"
	.string "The rock giant. Sand pours out of the\n"
	.string "sky on both sides of it.\p"
	.string "The people are no taller than its foot,\n"
	.string "and they have their arms up. It isn't\l"
	.string "clear whether they're afraid.$"

TanglynTown_MuralHall_EventScript_Mural4_Text_0:
# 27 "data/maps/TanglynTown_MuralHall/scripts.pory"
	.string "The ice giant. It's the only blue in the\n"
	.string "room, so somebody must have carried the\l"
	.string "colour a very long way.\p"
	.string "Under it, a row of people walk in single\n"
	.string "file through snow.$"

TanglynTown_MuralHall_EventScript_Mural5_Text_0:
# 34 "data/maps/TanglynTown_MuralHall/scripts.pory"
	.string "The dragon giant. It has no body, only a\n"
	.string "head, with a mountain where the rest\l"
	.string "should be.\p"
	.string "At the top of the mountain there's a\n"
	.string "stair, and nobody on it.$"

TanglynTown_MuralHall_EventScript_SeenAll_Text_0:
# 46 "data/maps/TanglynTown_MuralHall/scripts.pory"
	.string "Maren: Outsider. Listen.\p"
	.string "…\p"
	.string "The wind's dropped. Do you hear? That's\n"
	.string "the dust coming down, all along the high\l"
	.string "road.\p"
	.string "The giants breathe, and the dust gets\n"
	.string "up. They settle when somebody looks at\l"
	.string "them properly. That's what my\l"
	.string "grandmother said, and I've dusted\l"
	.string "these five for thirty years without it\l"
	.string "working once.\p"
	.string "It must want somebody who's met them.$"

TanglynTown_MuralHall_EventScript_Mural6_Text_0:
# 58 "data/maps/TanglynTown_MuralHall/scripts.pory"
	.string "The white has been cleaned off. Behind\n"
	.string "it is a sixth giant, far bigger than the\l"
	.string "other five, with ropes of stone wound\l"
	.string "round its arms. Its eyes are shut.\p"
	.string "Under its feet are three lakes, seen\n"
	.string "from above, each with one small island.\p"
	.string "A red ring round the first, by a city\n"
	.string "with trees all round it. A gold one round\l"
	.string "the second, under a long cliff. A blue\l"
	.string "one round the third, out on a point, with\l"
	.string "the sea on three sides.\p"
	.string "Somebody small is floating over each of\n"
	.string "them, and all three have their eyes shut\l"
	.string "too.$"

TanglynTown_MuralHall_EventScript_Mural6_Text_1:
# 60 "data/maps/TanglynTown_MuralHall/scripts.pory"
	.string "This one has been painted over, quickly,\n"
	.string "by somebody in a hurry.\p"
	.string "A shape shows through the white, far\n"
	.string "bigger than any of the five, with its\l"
	.string "arms spread wide. Three rings show at\l"
	.string "its feet. One red, one blue, one gold.$"

TanglynTown_MuralHall_EventScript_Maren_Text_0:
# 68 "data/maps/TanglynTown_MuralHall/scripts.pory"
	.string "Maren: You've met two of the giants,\n"
	.string "Outsider. Then you've a right to see\l"
	.string "them all.\p"
	.string "Five giants, shut away in five places by\n"
	.string "the people who painted this. The walls\l"
	.string "say why. While even one sleeps, the top\l"
	.string "of the mountain stays shut.\p"
	.string "A man in blue came to see them last\n"
	.string "month. He didn't look at the paintings.\l"
	.string "He counted them, and he asked me where\l"
	.string "the stair began.$"

TanglynTown_MuralHall_EventScript_Maren_Text_1:
# 70 "data/maps/TanglynTown_MuralHall/scripts.pory"
	.string "Maren: The sixth one's clean, Outsider!\n"
	.string "The night the storm stopped, the white\l"
	.string "came off in my hands. All of it.\p"
	.string "Three lakes. They painted over them so\n"
	.string "that nobody would go and look. One by\l"
	.string "Ube City, one under the cliffs of Route\l"
	.string "406, and one on the point on Route 408.\l"
	.string "I'd go at once, if I were you.$"

TanglynTown_MuralHall_EventScript_Maren_Text_2:
# 72 "data/maps/TanglynTown_MuralHall/scripts.pory"
	.string "Maren: And the big one at the top,\n"
	.string "above the five? That's the king of the\l"
	.string "giants. It was here before them. It\l"
	.string "made them.\p"
	.string "When the land was in pieces, the king\n"
	.string "pulled it together with ropes of stone,\l"
	.string "and lay down under it to hold it still.\l"
	.string "The five were set to sleep round it, to\l"
	.string "keep it company.\p"
	.string "The old saying goes like this. If all\n"
	.string "five wake together, the king wakes. And\l"
	.string "when the king wakes, the land moves\l"
	.string "again.\p"
	.string "Somebody painted over it, a long time\n"
	.string "ago. I've always thought they were\l"
	.string "afraid of somebody reading it.$"

TanglynTown_MuralHall_EventScript_Maren_Text_3:
# 74 "data/maps/TanglynTown_MuralHall/scripts.pory"
	.string "Maren: Look at each of the five, and\n"
	.string "take your time. Nobody ever does.$"

TanglynTown_MuralHall_EventScript_Girl_Text_0:
# 81 "data/maps/TanglynTown_MuralHall/scripts.pory"
	.string "I like the one with the rings best,\n"
	.string "because nobody can tell me I'm wrong\l"
	.string "about it, Outsider.$"
