BuraCity_Library_MapScripts::
	.byte 0


BuraCity_Library_EventScript_Librarian::
# 7 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Librarian_Text_0, MSGBOX_NPC
	return


BuraCity_Library_EventScript_Storyteller::
# 11 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Storyteller_Text_0, MSGBOX_NPC
	return


BuraCity_Library_EventScript_Kid1::
# 15 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Kid1_Text_0, MSGBOX_NPC
	return


BuraCity_Library_EventScript_Kid2::
# 19 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Kid2_Text_0, MSGBOX_NPC
	return


BuraCity_Library_EventScript_Kid3::
# 23 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Kid3_Text_0, MSGBOX_NPC
	return


BuraCity_Library_EventScript_Kid4::
# 27 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Kid4_Text_0, MSGBOX_NPC
	return


BuraCity_Library_EventScript_Browser::
# 31 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Browser_Text_0, MSGBOX_NPC
	return


BuraCity_Library_EventScript_Student::
# 35 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Student_Text_0, MSGBOX_NPC
	return


BuraCity_Library_EventScript_Napper::
# 39 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Napper_Text_0, MSGBOX_NPC
	return


BuraCity_Library_EventScript_CaseWatcher::
# 43 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_CaseWatcher_Text_0, MSGBOX_NPC
	return


BuraCity_Library_EventScript_HexManiac::
# 47 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_HexManiac_Text_0, MSGBOX_NPC
	return


BuraCity_Library_EventScript_PaperReader::
# 51 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_PaperReader_Text_0, MSGBOX_NPC
	return


BuraCity_Library_EventScript_FrontPageReader::
# 55 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_FrontPageReader_Text_0, MSGBOX_NPC
	return


BuraCity_Library_EventScript_Trader::
# 60 "data/maps/BuraCity_Library/scripts.pory"
	lock
# 61 "data/maps/BuraCity_Library/scripts.pory"
	faceplayer
# 62 "data/maps/BuraCity_Library/scripts.pory"
	goto_if_set FLAG_BURA_LIBRARY_TRADE_DONE, BuraCity_Library_EventScript_Trader_2
# 67 "data/maps/BuraCity_Library/scripts.pory"
	ingame_trade INGAME_TRADE_BURA_LIBRARY_NATU, BuraCity_Library_Text_WantTrade, BuraCity_Library_EventScript_Decline, BuraCity_Library_EventScript_WrongMon, BuraCity_Library_Text_TradeDone
# 68 "data/maps/BuraCity_Library/scripts.pory"
	setflag FLAG_BURA_LIBRARY_TRADE_DONE
# 69 "data/maps/BuraCity_Library/scripts.pory"
	release
	return

BuraCity_Library_EventScript_Trader_2:
# 63 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Trader_Text_0
# 64 "data/maps/BuraCity_Library/scripts.pory"
	release
	end


BuraCity_Library_EventScript_Decline::
# 73 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Decline_Text_0
# 74 "data/maps/BuraCity_Library/scripts.pory"
	release
	return


BuraCity_Library_EventScript_WrongMon::
# 78 "data/maps/BuraCity_Library/scripts.pory"
	bufferspeciesname STR_VAR_1, VAR_0x8009
# 79 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_WrongMon_Text_0
# 80 "data/maps/BuraCity_Library/scripts.pory"
	release
	return


BuraCity_Library_EventScript_UnownBook::
# 93 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_UnownBook_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_FrontPage::
# 98 "data/maps/BuraCity_Library/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, BuraCity_Library_EventScript_FrontPage_1
# 100 "data/maps/BuraCity_Library/scripts.pory"
	goto_if_set FLAG_SYS_GAME_CLEAR, BuraCity_Library_EventScript_FrontPage_2
# 102 "data/maps/BuraCity_Library/scripts.pory"
	goto_if_set FLAG_MATT_SHIP_DEFEATED, BuraCity_Library_EventScript_FrontPage_3
# 104 "data/maps/BuraCity_Library/scripts.pory"
	goto_if_set FLAG_WATER_PETITION_RESULT, BuraCity_Library_EventScript_FrontPage_4
# 106 "data/maps/BuraCity_Library/scripts.pory"
	goto_if_set FLAG_INKA_CITY_LIGHTS_BACK, BuraCity_Library_EventScript_FrontPage_5
# 108 "data/maps/BuraCity_Library/scripts.pory"
	goto_if_set FLAG_DESALINATION_PLANT_DESTROYED, BuraCity_Library_EventScript_FrontPage_6
# 110 "data/maps/BuraCity_Library/scripts.pory"
	goto_if_set FLAG_POWER_PLANT_SAVED, BuraCity_Library_EventScript_FrontPage_7
# 112 "data/maps/BuraCity_Library/scripts.pory"
	goto_if_set FLAG_CHANGU_TOWER_MATT_DEFEATED, BuraCity_Library_EventScript_FrontPage_8
# 115 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_FrontPage_Text_8, MSGBOX_SIGN
	return

BuraCity_Library_EventScript_FrontPage_1:
# 99 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_FrontPage_Text_0, MSGBOX_SIGN
	return

BuraCity_Library_EventScript_FrontPage_2:
# 101 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_FrontPage_Text_1, MSGBOX_SIGN
	return

BuraCity_Library_EventScript_FrontPage_3:
# 103 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_FrontPage_Text_2, MSGBOX_SIGN
	return

BuraCity_Library_EventScript_FrontPage_4:
# 105 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_FrontPage_Text_3, MSGBOX_SIGN
	return

BuraCity_Library_EventScript_FrontPage_5:
# 107 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_FrontPage_Text_4, MSGBOX_SIGN
	return

BuraCity_Library_EventScript_FrontPage_6:
# 109 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_FrontPage_Text_5, MSGBOX_SIGN
	return

BuraCity_Library_EventScript_FrontPage_7:
# 111 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_FrontPage_Text_6, MSGBOX_SIGN
	return

BuraCity_Library_EventScript_FrontPage_8:
# 113 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_FrontPage_Text_7, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_BackIssues::
# 120 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_BackIssues_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Returns::
# 124 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Returns_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Blackboard::
# 128 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Blackboard_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Shelf1::
# 133 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Shelf1_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Shelf2::
# 137 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Shelf2_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Shelf3::
# 141 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Shelf3_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Shelf4::
# 145 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Shelf4_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Shelf5::
# 149 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Shelf5_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Shelf6::
# 153 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Shelf6_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Shelf7::
# 157 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Shelf7_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Shelf8::
# 161 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Shelf8_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Shelf9::
# 165 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Shelf9_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Shelf10::
# 169 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Shelf10_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Shelf11::
# 173 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Shelf11_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Shelf12::
# 177 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Shelf12_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Shelf13::
# 181 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Shelf13_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Shelf14::
# 185 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Shelf14_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Shelf15::
# 189 "data/maps/BuraCity_Library/scripts.pory"
	msgbox BuraCity_Library_EventScript_Shelf15_Text_0, MSGBOX_SIGN
	return


BuraCity_Library_EventScript_Librarian_Text_0:
# 7 "data/maps/BuraCity_Library/scripts.pory"
	.string "Welcome to the Bura City library.\n"
	.string "Membership is free, and so is the quiet.\l"
	.string "Please keep it that way.$"

BuraCity_Library_EventScript_Storyteller_Text_0:
# 11 "data/maps/BuraCity_Library/scripts.pory"
	.string "…and so the first Orchid grew where the\n"
	.string "river met the sea. Every Pokémon in\l"
	.string "Tosa came to see it, and not one of them\l"
	.string "picked it.\p"
	.string "That's the end. No, there isn't a dragon\n"
	.string "in it. Next week, maybe.$"

BuraCity_Library_EventScript_Kid1_Text_0:
# 15 "data/maps/BuraCity_Library/scripts.pory"
	.string "Shh! She's at the good bit.$"

BuraCity_Library_EventScript_Kid2_Text_0:
# 19 "data/maps/BuraCity_Library/scripts.pory"
	.string "I've heard this one four times. I still\n"
	.string "don't know why nobody picks it.$"

BuraCity_Library_EventScript_Kid3_Text_0:
# 23 "data/maps/BuraCity_Library/scripts.pory"
	.string "My mum says if I sit still for story hour\n"
	.string "I can have kaya toast.$"

BuraCity_Library_EventScript_Kid4_Text_0:
# 27 "data/maps/BuraCity_Library/scripts.pory"
	.string "There should be a dragon in it.$"

BuraCity_Library_EventScript_Browser_Text_0:
# 31 "data/maps/BuraCity_Library/scripts.pory"
	.string "I've read every book on this shelf.\n"
	.string "Twice. Now I read the covers.$"

BuraCity_Library_EventScript_Student_Text_0:
# 35 "data/maps/BuraCity_Library/scripts.pory"
	.string "Exams next week. I've been on the same\n"
	.string "page since nine o'clock.$"

BuraCity_Library_EventScript_Napper_Text_0:
# 39 "data/maps/BuraCity_Library/scripts.pory"
	.string "Zzz… Not asleep. Resting my eyes. On\n"
	.string "the bookcase.$"

BuraCity_Library_EventScript_CaseWatcher_Text_0:
# 43 "data/maps/BuraCity_Library/scripts.pory"
	.string "Nobody can read that book. Not yet. I\n"
	.string "come in every day, in case it's changed\l"
	.string "its mind.$"

BuraCity_Library_EventScript_HexManiac_Text_0:
# 47 "data/maps/BuraCity_Library/scripts.pory"
	.string "The shapes in the Unown book look back\n"
	.string "at you, you know. Only when you've\l"
	.string "stopped looking.$"

BuraCity_Library_EventScript_PaperReader_Text_0:
# 51 "data/maps/BuraCity_Library/scripts.pory"
	.string "I read the paper from the back. The\n"
	.string "weather first, then the puzzles. The\l"
	.string "news can wait.$"

BuraCity_Library_EventScript_FrontPageReader_Text_0:
# 55 "data/maps/BuraCity_Library/scripts.pory"
	.string "They only print one copy of the front\n"
	.string "page for in here. You have to queue for\l"
	.string "it.$"

BuraCity_Library_EventScript_Trader_Text_0:
# 63 "data/maps/BuraCity_Library/scripts.pory"
	.string "My Psyduck holds its head all through\n"
	.string "my revision. It's a comfort, somehow. Is\l"
	.string "Folio reading for you?$"

BuraCity_Library_EventScript_Decline_Text_0:
# 73 "data/maps/BuraCity_Library/scripts.pory"
	.string "That's all right. Folio hasn't noticed\n"
	.string "you anyway.$"

BuraCity_Library_EventScript_WrongMon_Text_0:
# 79 "data/maps/BuraCity_Library/scripts.pory"
	.string "That isn't a {STR_VAR_1}. Even I can\n"
	.string "see that, and I've been reading since\l"
	.string "nine.$"

BuraCity_Library_EventScript_UnownBook_Text_0:
# 93 "data/maps/BuraCity_Library/scripts.pory"
	.string "Behind the rope, a book lies open in the\n"
	.string "glass case. Its pages are covered in\l"
	.string "little shapes like eyes and hands.\p"
	.string "The card beside it says that nobody has\n"
	.string "ever read it.$"

BuraCity_Library_EventScript_FrontPage_Text_0:
# 99 "data/maps/BuraCity_Library/scripts.pory"
	.string "Today's paper. “MOUNTAIN STILL. Team\n"
	.string "Torrent's leader is held on Mt. Drake,\l"
	.string "and the sea comes back to Tiksi's\l"
	.string "shore.”$"

BuraCity_Library_EventScript_FrontPage_Text_1:
# 101 "data/maps/BuraCity_Library/scripts.pory"
	.string "Today's paper. “A NEW CHAMPION. Victory\n"
	.string "Village cheers a Trainer that nobody\l"
	.string "had heard of a year ago.” There's a\l"
	.string "photograph. You look tired in it.$"

BuraCity_Library_EventScript_FrontPage_Text_2:
# 103 "data/maps/BuraCity_Library/scripts.pory"
	.string "Today's paper. “SHIP TAKEN OFF\n"
	.string "WAVEBREAK. Police board Marlin Co.'s\l"
	.string "vessel. Its owner is nowhere to be\l"
	.string "found.”$"

BuraCity_Library_EventScript_FrontPage_Text_3:
# 105 "data/maps/BuraCity_Library/scripts.pory"
	.string "Today's paper. “TOSA HAS ITS SAY. The\n"
	.string "water petition is counted, and the\l"
	.string "queue at the wells is shorter.”$"

BuraCity_Library_EventScript_FrontPage_Text_4:
# 107 "data/maps/BuraCity_Library/scripts.pory"
	.string "Today's paper. “INKA'S LIGHTS ARE ON.\n"
	.string "The last dark city in Tosa has its power\l"
	.string "back.”$"

BuraCity_Library_EventScript_FrontPage_Text_5:
# 109 "data/maps/BuraCity_Library/scripts.pory"
	.string "Today's paper. “PLANT BLAST. The\n"
	.string "Desalination Plant is gone. Don't waste\l"
	.string "a drop, says City Hall.”$"

BuraCity_Library_EventScript_FrontPage_Text_6:
# 111 "data/maps/BuraCity_Library/scripts.pory"
	.string "Today's paper. “POWER BACK. Every town\n"
	.string "has its lights again, all but Inka City.”$"

BuraCity_Library_EventScript_FrontPage_Text_7:
# 113 "data/maps/BuraCity_Library/scripts.pory"
	.string "Today's paper. “TROUBLE AT THE\n"
	.string "AIRPORT. A gang in blue held Changu's\l"
	.string "control tower for a night. A young\l"
	.string "Trainer sent them packing.”$"

BuraCity_Library_EventScript_FrontPage_Text_8:
# 115 "data/maps/BuraCity_Library/scripts.pory"
	.string "Today's paper. “BURA'S HAWKERS DO IT\n"
	.string "AGAIN. The chicken rice stall keeps its\l"
	.string "prize for the third year running.”\l"
	.string "There's a photograph of a Pokémon on\l"
	.string "the beach.$"

BuraCity_Library_EventScript_BackIssues_Text_0:
# 120 "data/maps/BuraCity_Library/scripts.pory"
	.string "Old papers, folded over the poles. The\n"
	.string "oldest is about the first ferry to Tosa\l"
	.string "Port. It cost a single coin.$"

BuraCity_Library_EventScript_Returns_Text_0:
# 124 "data/maps/BuraCity_Library/scripts.pory"
	.string "Books waiting to go back on the\n"
	.string "shelves. The one on top is overdue by\l"
	.string "eleven years.$"

BuraCity_Library_EventScript_Blackboard_Text_0:
# 128 "data/maps/BuraCity_Library/scripts.pory"
	.string "Story hour is chalked on the\n"
	.string "blackboard, with a drawing of an orchid.\l"
	.string "Somebody has added a dragon.$"

BuraCity_Library_EventScript_Shelf1_Text_0:
# 133 "data/maps/BuraCity_Library/scripts.pory"
	.string "“The Pokémon of Tosa, Volume One.”\n"
	.string "Volume Two has been out since before\l"
	.string "you were born.$"

BuraCity_Library_EventScript_Shelf2_Text_0:
# 137 "data/maps/BuraCity_Library/scripts.pory"
	.string "Cookbooks. “One Hundred Ways with\n"
	.string "Chicken Rice.” Ninety-nine of them are\l"
	.string "the same.$"

BuraCity_Library_EventScript_Shelf3_Text_0:
# 141 "data/maps/BuraCity_Library/scripts.pory"
	.string "Maps of Tosa, old and new. On the\n"
	.string "oldest, the sea comes right up to where\l"
	.string "Bura stands.$"

BuraCity_Library_EventScript_Shelf4_Text_0:
# 145 "data/maps/BuraCity_Library/scripts.pory"
	.string "“Cats of the Straits.” A whole shelf of\n"
	.string "them. Bura's Gym Leader has signed\l"
	.string "every one.$"

BuraCity_Library_EventScript_Shelf5_Text_0:
# 149 "data/maps/BuraCity_Library/scripts.pory"
	.string "Poetry. A pressed orchid falls out of\n"
	.string "one of the books. You put it back.$"

BuraCity_Library_EventScript_Shelf6_Text_0:
# 153 "data/maps/BuraCity_Library/scripts.pory"
	.string "“Berries and How to Grow Them.”\n"
	.string "Somebody from Pinestamp has written\l"
	.string "“WRONG” in the margins.$"

BuraCity_Library_EventScript_Shelf7_Text_0:
# 157 "data/maps/BuraCity_Library/scripts.pory"
	.string "Books on battling. “Type Matchups for\n"
	.string "Beginners” is the most borrowed book in\l"
	.string "the library.$"

BuraCity_Library_EventScript_Shelf8_Text_0:
# 161 "data/maps/BuraCity_Library/scripts.pory"
	.string "Ghost stories. One is about the old road\n"
	.string "through Kantu Falls. Nobody walks it at\l"
	.string "night.$"

BuraCity_Library_EventScript_Shelf9_Text_0:
# 165 "data/maps/BuraCity_Library/scripts.pory"
	.string "Shipping timetables, one for every year\n"
	.string "since the port opened. They're all late.$"

BuraCity_Library_EventScript_Shelf10_Text_0:
# 169 "data/maps/BuraCity_Library/scripts.pory"
	.string "“The Sevii Islands: A Traveller's\n"
	.string "Guide.” The islands look much closer in\l"
	.string "the pictures.$"

BuraCity_Library_EventScript_Shelf11_Text_0:
# 173 "data/maps/BuraCity_Library/scripts.pory"
	.string "Crossword books. Every one of them has\n"
	.string "been finished in pen.$"

BuraCity_Library_EventScript_Shelf12_Text_0:
# 177 "data/maps/BuraCity_Library/scripts.pory"
	.string "Books about the weather. They agree\n"
	.string "that it will be hot, and then it will rain.$"

BuraCity_Library_EventScript_Shelf13_Text_0:
# 181 "data/maps/BuraCity_Library/scripts.pory"
	.string "“A History of Silph Co.” The chapter on\n"
	.string "Porygon is longer than all the others\l"
	.string "put together.$"

BuraCity_Library_EventScript_Shelf14_Text_0:
# 185 "data/maps/BuraCity_Library/scripts.pory"
	.string "Children's books, chewed at the\n"
	.string "corners. A Skitty did it, according to\l"
	.string "the sign.$"

BuraCity_Library_EventScript_Shelf15_Text_0:
# 189 "data/maps/BuraCity_Library/scripts.pory"
	.string "“Old Tales of the Far North.” Giants who\n"
	.string "sleep in the rock, and something bigger\l"
	.string "that sleeps beneath them.$"

BuraCity_Library_Text_WantTrade::
# 83 "data/maps/BuraCity_Library/scripts.pory"
	.string "My {STR_VAR_2} stares at the same\n"
	.string "page all day and never turns it. I think\l"
	.string "it wants a Trainer who goes outside.\p"
	.string "Would you trade me a {STR_VAR_1} for\n"
	.string "it? One with a headache would keep me\l"
	.string "company.$"

BuraCity_Library_Text_TradeDone::
# 87 "data/maps/BuraCity_Library/scripts.pory"
	.string "Thank you. My new {STR_VAR_1} is\n"
	.string "holding its head already. Look after\l"
	.string "Folio. It likes the bit just before the\l"
	.string "end of a chapter.$"
