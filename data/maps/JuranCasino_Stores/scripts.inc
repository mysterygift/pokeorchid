JuranCasino_Stores_MapScripts::
# 6 "data/maps/JuranCasino_Stores/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, JuranCasino_Stores_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 9 "data/maps/JuranCasino_Stores/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, JuranCasino_Stores_MapScripts_MAP_SCRIPT_ON_LOAD
# 15 "data/maps/JuranCasino_Stores/scripts.pory"
	map_script MAP_SCRIPT_ON_RESUME, JuranCasino_Stores_MapScripts_MAP_SCRIPT_ON_RESUME
	.byte 0

JuranCasino_Stores_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 7 "data/maps/JuranCasino_Stores/scripts.pory"
	call JuranCasino_EventScript_SetPeople
	return

JuranCasino_Stores_MapScripts_MAP_SCRIPT_ON_LOAD:
# 10 "data/maps/JuranCasino_Stores/scripts.pory"
	callnative JuranCasino_GetState
# 11 "data/maps/JuranCasino_Stores/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_LEDGER
	goto_if_ge JuranCasino_Stores_MapScripts_MAP_SCRIPT_ON_LOAD_1
	return

JuranCasino_Stores_MapScripts_MAP_SCRIPT_ON_LOAD_1:
# 12 "data/maps/JuranCasino_Stores/scripts.pory"
	call JuranCasino_Stores_EventScript_OpenDoors
	return

JuranCasino_Stores_MapScripts_MAP_SCRIPT_ON_RESUME:
# 16 "data/maps/JuranCasino_Stores/scripts.pory"
	setstepcallback STEP_CB_CASINO_CAGES
	return


JuranCasino_Stores_EventScript_OpenDoors:
# 21 "data/maps/JuranCasino_Stores/scripts.pory"
	setmetatile 21, 0, METATILE_JuranCasinoBack_StoresDoor_TopLeft, TRUE
# 22 "data/maps/JuranCasino_Stores/scripts.pory"
	setmetatile 22, 0, METATILE_JuranCasinoBack_StoresDoor_TopRight, TRUE
# 23 "data/maps/JuranCasino_Stores/scripts.pory"
	setmetatile 21, 1, METATILE_JuranCasinoBack_StoresDoor_Left, FALSE
# 24 "data/maps/JuranCasino_Stores/scripts.pory"
	setmetatile 22, 1, METATILE_JuranCasinoBack_StoresDoor_Right, FALSE
	return


JuranCasino_Stores_EventScript_Doors::
# 29 "data/maps/JuranCasino_Stores/scripts.pory"
	lockall
# 30 "data/maps/JuranCasino_Stores/scripts.pory"
	callnative JuranCasino_GetState
# 31 "data/maps/JuranCasino_Stores/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_LEDGER
	goto_if_lt JuranCasino_Stores_EventScript_Doors_2
JuranCasino_Stores_EventScript_Doors_1:
# 34 "data/maps/JuranCasino_Stores/scripts.pory"
	releaseall
	end

JuranCasino_Stores_EventScript_Doors_2:
# 32 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Doors_Text_0
	goto JuranCasino_Stores_EventScript_Doors_1


JuranCasino_Stores_EventScript_Ledger::
# 39 "data/maps/JuranCasino_Stores/scripts.pory"
	lockall
# 40 "data/maps/JuranCasino_Stores/scripts.pory"
	callnative JuranCasino_GetState
# 41 "data/maps/JuranCasino_Stores/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_LEDGER
	goto_if_ge JuranCasino_Stores_EventScript_Ledger_2
# 46 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Ledger_Text_1
# 47 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Ledger_Text_2
# 48 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Ledger_Text_3
# 49 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Ledger_Text_4
# 50 "data/maps/JuranCasino_Stores/scripts.pory"
	closemessage
# 51 "data/maps/JuranCasino_Stores/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 52 "data/maps/JuranCasino_Stores/scripts.pory"
	message JuranCasino_Stores_EventScript_Ledger_Text_5
# 53 "data/maps/JuranCasino_Stores/scripts.pory"
	waitfanfare
# 54 "data/maps/JuranCasino_Stores/scripts.pory"
	waitmessage
# 55 "data/maps/JuranCasino_Stores/scripts.pory"
	setvar VAR_0x8004, JURAN_CASINO_LEDGER
# 56 "data/maps/JuranCasino_Stores/scripts.pory"
	callnative JuranCasino_SetState
# 57 "data/maps/JuranCasino_Stores/scripts.pory"
	call JuranCasino_Stores_EventScript_OpenDoors
# 58 "data/maps/JuranCasino_Stores/scripts.pory"
	special DrawWholeMapView
# 59 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Ledger_Text_6
# 60 "data/maps/JuranCasino_Stores/scripts.pory"
	releaseall
	end

JuranCasino_Stores_EventScript_Ledger_2:
# 42 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Ledger_Text_0
# 43 "data/maps/JuranCasino_Stores/scripts.pory"
	releaseall
	end


JuranCasino_Stores_EventScript_Cage:
# 67 "data/maps/JuranCasino_Stores/scripts.pory"
	callnative JuranCasino_GetState
# 68 "data/maps/JuranCasino_Stores/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_LEDGER
	goto_if_lt JuranCasino_Stores_EventScript_Cage_2
# 73 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Cage_Text_1, MSGBOX_YESNO
# 74 "data/maps/JuranCasino_Stores/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq JuranCasino_Stores_EventScript_Cage_5
# 79 "data/maps/JuranCasino_Stores/scripts.pory"
	closemessage
# 80 "data/maps/JuranCasino_Stores/scripts.pory"
	playse SE_UNLOCK
# 81 "data/maps/JuranCasino_Stores/scripts.pory"
	delay 30
# 82 "data/maps/JuranCasino_Stores/scripts.pory"
	fadescreenswapbuffers FADE_TO_BLACK
	return

JuranCasino_Stores_EventScript_Cage_2:
# 69 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Cage_Text_0
# 70 "data/maps/JuranCasino_Stores/scripts.pory"
	releaseall
	end

JuranCasino_Stores_EventScript_Cage_5:
# 75 "data/maps/JuranCasino_Stores/scripts.pory"
	closemessage
# 76 "data/maps/JuranCasino_Stores/scripts.pory"
	releaseall
	end


JuranCasino_Stores_EventScript_Freed:
# 87 "data/maps/JuranCasino_Stores/scripts.pory"
	delay 20
# 88 "data/maps/JuranCasino_Stores/scripts.pory"
	fadescreenswapbuffers FADE_FROM_BLACK
	return


JuranCasino_Stores_EventScript_Glimmet::
# 93 "data/maps/JuranCasino_Stores/scripts.pory"
	lockall
# 94 "data/maps/JuranCasino_Stores/scripts.pory"
	playmoncry SPECIES_GLIMMET, CRY_MODE_NORMAL
# 95 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Glimmet_Text_0
# 96 "data/maps/JuranCasino_Stores/scripts.pory"
	waitmoncry
# 97 "data/maps/JuranCasino_Stores/scripts.pory"
	call JuranCasino_Stores_EventScript_Cage
# 98 "data/maps/JuranCasino_Stores/scripts.pory"
	removeobject LOCALID_JURAN_CASINO_GLIMMET
# 99 "data/maps/JuranCasino_Stores/scripts.pory"
	call JuranCasino_Stores_EventScript_Freed
# 100 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Glimmet_Text_1
# 101 "data/maps/JuranCasino_Stores/scripts.pory"
	releaseall
	end


JuranCasino_Stores_EventScript_Komala::
# 106 "data/maps/JuranCasino_Stores/scripts.pory"
	lockall
# 107 "data/maps/JuranCasino_Stores/scripts.pory"
	playmoncry SPECIES_KOMALA, CRY_MODE_NORMAL
# 108 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Komala_Text_0
# 109 "data/maps/JuranCasino_Stores/scripts.pory"
	waitmoncry
# 110 "data/maps/JuranCasino_Stores/scripts.pory"
	call JuranCasino_Stores_EventScript_Cage
# 111 "data/maps/JuranCasino_Stores/scripts.pory"
	removeobject LOCALID_JURAN_CASINO_KOMALA
# 112 "data/maps/JuranCasino_Stores/scripts.pory"
	call JuranCasino_Stores_EventScript_Freed
# 113 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Komala_Text_1
# 114 "data/maps/JuranCasino_Stores/scripts.pory"
	releaseall
	end


JuranCasino_Stores_EventScript_Sinistea::
# 119 "data/maps/JuranCasino_Stores/scripts.pory"
	lockall
# 120 "data/maps/JuranCasino_Stores/scripts.pory"
	playmoncry SPECIES_SINISTEA, CRY_MODE_NORMAL
# 121 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Sinistea_Text_0
# 122 "data/maps/JuranCasino_Stores/scripts.pory"
	waitmoncry
# 123 "data/maps/JuranCasino_Stores/scripts.pory"
	call JuranCasino_Stores_EventScript_Cage
# 124 "data/maps/JuranCasino_Stores/scripts.pory"
	removeobject LOCALID_JURAN_CASINO_SINISTEA
# 125 "data/maps/JuranCasino_Stores/scripts.pory"
	call JuranCasino_Stores_EventScript_Freed
# 126 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Sinistea_Text_1
# 127 "data/maps/JuranCasino_Stores/scripts.pory"
	releaseall
	end


JuranCasino_Stores_EventScript_Tadbulb::
# 132 "data/maps/JuranCasino_Stores/scripts.pory"
	lockall
# 133 "data/maps/JuranCasino_Stores/scripts.pory"
	playmoncry SPECIES_TADBULB, CRY_MODE_NORMAL
# 134 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Tadbulb_Text_0
# 135 "data/maps/JuranCasino_Stores/scripts.pory"
	waitmoncry
# 136 "data/maps/JuranCasino_Stores/scripts.pory"
	call JuranCasino_Stores_EventScript_Cage
# 137 "data/maps/JuranCasino_Stores/scripts.pory"
	removeobject LOCALID_JURAN_CASINO_TADBULB
# 138 "data/maps/JuranCasino_Stores/scripts.pory"
	call JuranCasino_Stores_EventScript_Freed
# 139 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Tadbulb_Text_1
# 140 "data/maps/JuranCasino_Stores/scripts.pory"
	releaseall
	end


JuranCasino_Stores_EventScript_EmptyCage::
# 145 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_EmptyCage_Text_0, MSGBOX_SIGN
	return


JuranCasino_Stores_EventScript_Crates::
# 149 "data/maps/JuranCasino_Stores/scripts.pory"
	callnative JuranCasino_GetState
# 150 "data/maps/JuranCasino_Stores/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge JuranCasino_Stores_EventScript_Crates_2
# 154 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Crates_Text_1, MSGBOX_SIGN
	end

JuranCasino_Stores_EventScript_Crates_2:
# 151 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Crates_Text_0, MSGBOX_SIGN
	end


JuranCasino_Stores_EventScript_Grunt1::
# 161 "data/maps/JuranCasino_Stores/scripts.pory"
	trainerbattle_single TRAINER_JURAN_CASINO_STORES_GRUNT_1, JuranCasino_Stores_Text_Grunt1Intro, JuranCasino_Stores_Text_Grunt1Defeat
# 162 "data/maps/JuranCasino_Stores/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, JuranCasino_Stores_EventScript_Grunt1_1
# 165 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Grunt1_Text_1, MSGBOX_AUTOCLOSE
	return

JuranCasino_Stores_EventScript_Grunt1_1:
# 163 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Grunt1_Text_0, MSGBOX_AUTOCLOSE
	return


JuranCasino_Stores_EventScript_Grunt2::
# 173 "data/maps/JuranCasino_Stores/scripts.pory"
	trainerbattle_single TRAINER_JURAN_CASINO_STORES_GRUNT_2, JuranCasino_Stores_Text_Grunt2Intro, JuranCasino_Stores_Text_Grunt2Defeat
# 174 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Grunt2_Text_0, MSGBOX_AUTOCLOSE
	return


JuranCasino_Stores_EventScript_Suit::
# 181 "data/maps/JuranCasino_Stores/scripts.pory"
	trainerbattle_single TRAINER_JURAN_CASINO_STORES_SUIT, JuranCasino_Stores_Text_SuitIntro, JuranCasino_Stores_Text_SuitDefeat
# 182 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Suit_Text_0, MSGBOX_AUTOCLOSE
	return


JuranCasino_Stores_EventScript_Porter::
# 191 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Porter_Text_0, MSGBOX_NPC
	return


JuranCasino_Stores_EventScript_Clerk::
# 195 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Clerk_Text_0, MSGBOX_NPC
	return


JuranCasino_Stores_EventScript_Cook::
# 199 "data/maps/JuranCasino_Stores/scripts.pory"
	msgbox JuranCasino_Stores_EventScript_Cook_Text_0, MSGBOX_NPC
	return


JuranCasino_Stores_EventScript_Doors_Text_0:
# 32 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "They want a number with eight figures\n"
	.string "in it. It'll be written down somewhere.\l"
	.string "It always is.$"

JuranCasino_Stores_EventScript_Ledger_Text_0:
# 42 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "This is where the ledger was.$"

JuranCasino_Stores_EventScript_Ledger_Text_1:
# 46 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "There's a ledger on top of this crate,\n"
	.string "under a ring of keys.$"

JuranCasino_Stores_EventScript_Ledger_Text_2:
# 47 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "“Juran City, weekly. For protection.\n"
	.string "Fruit stall, 500. Noodle stall, 800.\l"
	.string "Flower stall: says no. Send the men in\l"
	.string "suits.”$"

JuranCasino_Stores_EventScript_Ledger_Text_3:
# 48 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "“Pinestamp: bakery, 1,000. Allotments:\n"
	.string "buy. Paid to T., for loading and for\l"
	.string "hands.”$"

JuranCasino_Stores_EventScript_Ledger_Text_4:
# 49 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "And inside the cover, in very neat\n"
	.string "writing: “Doors, stores. Do NOT write\l"
	.string "this down. 2 0 0 4 0 9 1 6.”$"

JuranCasino_Stores_EventScript_Ledger_Text_5:
# 52 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "{PLAYER} took the ledger and the\n"
	.string "keys!$"

JuranCasino_Stores_EventScript_Ledger_Text_6:
# 59 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "With that number, the doors will open.\n"
	.string "And one of these keys must fit the\l"
	.string "cages.$"

JuranCasino_Stores_EventScript_Cage_Text_0:
# 69 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "The cage is padlocked. Somebody must\n"
	.string "have the keys.$"

JuranCasino_Stores_EventScript_Cage_Text_1:
# 73 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "One of the keys fits! Open the cage?$"

JuranCasino_Stores_EventScript_Glimmet_Text_0:
# 95 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "Glimmet: Glim… mih.\p"
	.string "It's a very long way from its cave.$"

JuranCasino_Stores_EventScript_Glimmet_Text_1:
# 100 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "Glimmet opened its petals for the first\n"
	.string "time in days, and floated off.$"

JuranCasino_Stores_EventScript_Komala_Text_0:
# 108 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "Komala: Zzz…\p"
	.string "It's hugging its log as tight as it can.$"

JuranCasino_Stores_EventScript_Komala_Text_1:
# 113 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "Komala walked straight out, log and all.\n"
	.string "It never woke up.$"

JuranCasino_Stores_EventScript_Sinistea_Text_0:
# 121 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "Sinistea: Teeeh!\p"
	.string "There's a price tag tied to its handle.$"

JuranCasino_Stores_EventScript_Sinistea_Text_1:
# 126 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "Sinistea swept out over the crates\n"
	.string "without spilling a drop.$"

JuranCasino_Stores_EventScript_Tadbulb_Text_0:
# 134 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "Tadbulb: Bzzt…\p"
	.string "Its light is very dim.$"

JuranCasino_Stores_EventScript_Tadbulb_Text_1:
# 139 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "Tadbulb lit up like a lamp, and hopped\n"
	.string "off towards the fresh air.$"

JuranCasino_Stores_EventScript_EmptyCage_Text_0:
# 145 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "This one's empty. The label says “Sold”.$"

JuranCasino_Stores_EventScript_Crates_Text_0:
# 151 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "“Carrots. Grown in Pinestamp.”\n"
	.string "And this time it's true.$"

JuranCasino_Stores_EventScript_Crates_Text_1:
# 154 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "“Product of” somewhere a long way\n"
	.string "away. The rest has been peeled off, and\l"
	.string "“Fresh from Pinestamp” stuck on top.$"

JuranCasino_Stores_EventScript_Grunt1_Text_0:
# 163 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "It's honest work, loading crates. If you\n"
	.string "don't look in the crates.$"

JuranCasino_Stores_EventScript_Grunt1_Text_1:
# 165 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "I joined Team Torrent to set Pokémon\n"
	.string "free. Now I feed them through the bars.\l"
	.string "Funny how that goes.$"

JuranCasino_Stores_EventScript_Grunt2_Text_0:
# 174 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "The ledger's on a crate up there, if you\n"
	.string "must know. He will write everything\l"
	.string "down.$"

JuranCasino_Stores_EventScript_Suit_Text_0:
# 182 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "The doors take a number, and I'm not\n"
	.string "telling you it. I can't. He changed it\l"
	.string "this morning.$"

JuranCasino_Stores_EventScript_Porter_Text_0:
# 191 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "Keep to the left, then up, for the\n"
	.string "offices. It's still a maze! But now the\l"
	.string "labels match what's inside.$"

JuranCasino_Stores_EventScript_Clerk_Text_0:
# 195 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "The cages go for scrap on Friday. I'll be\n"
	.string "the first to wave them off.$"

JuranCasino_Stores_EventScript_Cook_Text_0:
# 199 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "Smell that! Real carrots. The last lot\n"
	.string "had been round the world, and tasted of\l"
	.string "it.$"

JuranCasino_Stores_Text_Grunt1Intro::
# 169 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "Deliveries round the back! Oh. You're\n"
	.string "not a delivery.$"

JuranCasino_Stores_Text_Grunt1Defeat::
# 170 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "Mind the crates! They're marked fragile.$"

JuranCasino_Stores_Text_Grunt2Intro::
# 177 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "There's nothing this way. Nothing at\n"
	.string "all! Why are you still walking?$"

JuranCasino_Stores_Text_Grunt2Defeat::
# 178 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "All right, there's one thing this way.$"

JuranCasino_Stores_Text_SuitIntro::
# 185 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "I collect for the boss. Today I think\n"
	.string "I'll collect you.$"

JuranCasino_Stores_Text_SuitDefeat::
# 186 "data/maps/JuranCasino_Stores/scripts.pory"
	.string "This is going in the ledger.$"
