JuranCity_MapScripts::
# 2 "data/maps/JuranCity/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, JuranCity_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 20 "data/maps/JuranCity/scripts.pory"
	map_script MAP_SCRIPT_ON_LOAD, JuranCity_MapScripts_MAP_SCRIPT_ON_LOAD
# 17 "data/maps/JuranCity/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, JuranCity_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

JuranCity_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/JuranCity/scripts.pory"
	setflag FLAG_VISITED_LILYCOVE_CITY
# 4 "data/maps/JuranCity/scripts.pory"
	call JuranCity_EventScript_OpenPoketopiaLine
# 6 "data/maps/JuranCity/scripts.pory"
	callnative JuranCasino_GetState
# 7 "data/maps/JuranCity/scripts.pory"
	compare VAR_0x8006, FALSE
	goto_if_eq JuranCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_2
JuranCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 11 "data/maps/JuranCity/scripts.pory"
	call PakStory_EventScript_PlaceOwner
# 12 "data/maps/JuranCity/scripts.pory"
	call PakStory_EventScript_CheckReady
# 13 "data/maps/JuranCity/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq JuranCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_5
	return

JuranCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_2:
# 8 "data/maps/JuranCity/scripts.pory"
	setflag FLAG_TEMP_1
	goto JuranCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_1

JuranCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_4:
# 14 "data/maps/JuranCity/scripts.pory"
	setvar VAR_TEMP_1, 1
	return

JuranCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_5:
# 13 "data/maps/JuranCity/scripts.pory"
	compare VAR_PAK_STORY, PAK_STORY_NONE
	goto_if_eq JuranCity_MapScripts_MAP_SCRIPT_ON_TRANSITION_4
	return

JuranCity_MapScripts_MAP_SCRIPT_ON_LOAD:
# 21 "data/maps/JuranCity/scripts.pory"
	callnative JuranCasino_SetCityDoors
	return

JuranCity_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 18 "data/maps/JuranCity/scripts.pory"
	map_script_2 VAR_TEMP_1, 1, PakStory_EventScript_Call
	.2byte 0


JuranCity_EventScript_OpenPoketopiaLine::
# 28 "data/maps/JuranCity/scripts.pory"
	settrainstation TRAIN_STATION_POKETOPIA_GATE, TRAIN_ACCESS_OPEN
# 29 "data/maps/JuranCity/scripts.pory"
	settrainstation TRAIN_STATION_CORRAL_CITY, TRAIN_ACCESS_OPEN
	return


JuranCity_EventScript_TownSign::
# 34 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_TownSign_Text_0, MSGBOX_SIGN
	return


JuranCity_EventScript_CasinoFrontDoor::
# 41 "data/maps/JuranCity/scripts.pory"
	callnative JuranCasino_GetState
# 42 "data/maps/JuranCity/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_lt JuranCity_EventScript_CasinoFrontDoor_2
JuranCity_EventScript_CasinoFrontDoor_1:
	end

JuranCity_EventScript_CasinoFrontDoor_2:
# 43 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_CasinoFrontDoor_Text_0, MSGBOX_SIGN
	goto JuranCity_EventScript_CasinoFrontDoor_1


JuranCity_EventScript_CasinoSideDoor::
# 49 "data/maps/JuranCity/scripts.pory"
	lockall
# 50 "data/maps/JuranCity/scripts.pory"
	callnative JuranCasino_GetState
# 51 "data/maps/JuranCity/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_OPENED
	goto_if_ge JuranCity_EventScript_CasinoSideDoor_2
# 55 "data/maps/JuranCity/scripts.pory"
	compare VAR_0x8006, TRUE
	goto_if_eq JuranCity_EventScript_CasinoSideDoor_5
# 60 "data/maps/JuranCity/scripts.pory"
	checkitem ITEM_CARD_KEY
# 61 "data/maps/JuranCity/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq JuranCity_EventScript_CasinoSideDoor_8
# 66 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_CasinoSideDoor_Text_2, MSGBOX_YESNO
# 67 "data/maps/JuranCity/scripts.pory"
	closemessage
# 68 "data/maps/JuranCity/scripts.pory"
	compare VAR_RESULT, YES
	goto_if_eq JuranCity_EventScript_CasinoSideDoor_11
JuranCity_EventScript_CasinoSideDoor_10:
# 77 "data/maps/JuranCity/scripts.pory"
	releaseall
	end

JuranCity_EventScript_CasinoSideDoor_2:
# 52 "data/maps/JuranCity/scripts.pory"
	releaseall
	end

JuranCity_EventScript_CasinoSideDoor_5:
# 56 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_CasinoSideDoor_Text_0
# 57 "data/maps/JuranCity/scripts.pory"
	releaseall
	end

JuranCity_EventScript_CasinoSideDoor_8:
# 62 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_CasinoSideDoor_Text_1
# 63 "data/maps/JuranCity/scripts.pory"
	releaseall
	end

JuranCity_EventScript_CasinoSideDoor_11:
# 69 "data/maps/JuranCity/scripts.pory"
	playse SE_CARD
# 70 "data/maps/JuranCity/scripts.pory"
	delay 30
# 71 "data/maps/JuranCity/scripts.pory"
	playse SE_UNLOCK
# 72 "data/maps/JuranCity/scripts.pory"
	setvar VAR_0x8004, JURAN_CASINO_OPENED
# 73 "data/maps/JuranCity/scripts.pory"
	callnative JuranCasino_SetState
# 74 "data/maps/JuranCity/scripts.pory"
	callnative JuranCasino_SetCityDoors
# 75 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_CasinoSideDoor_Text_3
	goto JuranCity_EventScript_CasinoSideDoor_10


JuranCity_EventScript_CasinoGuard::
# 82 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_CasinoGuard_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Sign2::
# 86 "data/maps/JuranCity/scripts.pory"
	callnative JuranCasino_GetState
# 87 "data/maps/JuranCity/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge JuranCity_EventScript_Sign2_2
# 91 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_CasinoFrontDoor_Text_0, MSGBOX_SIGN
	return

JuranCity_EventScript_Sign2_2:
# 88 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Sign2_Text_0, MSGBOX_SIGN
	end


JuranCity_EventScript_Npc1::
# 95 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc1_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Npc2::
# 99 "data/maps/JuranCity/scripts.pory"
	callnative JuranCasino_GetState
# 100 "data/maps/JuranCity/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge JuranCity_EventScript_Npc2_2
# 104 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc2_Text_1, MSGBOX_NPC
	return

JuranCity_EventScript_Npc2_2:
# 101 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc2_Text_0, MSGBOX_NPC
	end


JuranCity_EventScript_Npc3::
# 109 "data/maps/JuranCity/scripts.pory"
	lock
# 110 "data/maps/JuranCity/scripts.pory"
	faceplayer
# 111 "data/maps/JuranCity/scripts.pory"
	callnative JuranCasino_GetState
# 112 "data/maps/JuranCity/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_GONE
	goto_if_lt JuranCity_EventScript_Npc3_2
# 114 "data/maps/JuranCity/scripts.pory"
	goto_if_unset FLAG_JURAN_CITY_STALLHOLDER_GIFT, JuranCity_EventScript_Npc3_3
# 125 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc3_Text_5
JuranCity_EventScript_Npc3_1:
# 127 "data/maps/JuranCity/scripts.pory"
	release
	end

JuranCity_EventScript_Npc3_2:
# 113 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc3_Text_0
	goto JuranCity_EventScript_Npc3_1

JuranCity_EventScript_Npc3_3:
# 115 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc3_Text_1
# 116 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc3_Text_2
# 117 "data/maps/JuranCity/scripts.pory"
	giveitem ITEM_AMULET_COIN
# 118 "data/maps/JuranCity/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq JuranCity_EventScript_Npc3_7
# 121 "data/maps/JuranCity/scripts.pory"
	setflag FLAG_JURAN_CITY_STALLHOLDER_GIFT
# 122 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc3_Text_4
	goto JuranCity_EventScript_Npc3_1

JuranCity_EventScript_Npc3_7:
# 119 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc3_Text_3
	goto JuranCity_EventScript_Npc3_1


JuranCity_EventScript_Npc4::
# 132 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc4_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Npc5::
# 136 "data/maps/JuranCity/scripts.pory"
	callnative JuranCasino_GetState
# 137 "data/maps/JuranCity/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge JuranCity_EventScript_Npc5_2
# 141 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc5_Text_1, MSGBOX_NPC
	return

JuranCity_EventScript_Npc5_2:
# 138 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Npc5_Text_0, MSGBOX_NPC
	end


JuranCity_EventScript_OfficeDoor::
# 147 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_OfficeDoor_Text_0, MSGBOX_SIGN
	return


JuranCity_EventScript_FlatsDoor::
# 151 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_FlatsDoor_Text_0, MSGBOX_SIGN
	return


JuranCity_EventScript_Downtown1::
# 155 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown1_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown2::
# 159 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown2_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown3::
# 163 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown3_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown4::
# 167 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown4_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown5::
# 171 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown5_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown6::
# 175 "data/maps/JuranCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_NONE
	goto_if_eq JuranCity_EventScript_Downtown6_1
# 175 "data/maps/JuranCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq JuranCity_EventScript_Downtown6_1
# 177 "data/maps/JuranCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_DIGGING
	goto_if_ge JuranCity_EventScript_Downtown6_2
# 180 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown6_Text_2, MSGBOX_NPC
	return

JuranCity_EventScript_Downtown6_1:
# 176 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown6_Text_0, MSGBOX_NPC
	return

JuranCity_EventScript_Downtown6_2:
# 178 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown6_Text_1, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown7::
# 185 "data/maps/JuranCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_eq JuranCity_EventScript_Downtown7_1
# 187 "data/maps/JuranCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_COURTNEY_BEATEN
	goto_if_eq JuranCity_EventScript_Downtown7_2
# 189 "data/maps/JuranCity/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge JuranCity_EventScript_Downtown7_3
# 192 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown7_Text_3, MSGBOX_NPC
	return

JuranCity_EventScript_Downtown7_1:
# 186 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown7_Text_0, MSGBOX_NPC
	return

JuranCity_EventScript_Downtown7_2:
# 188 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown7_Text_1, MSGBOX_NPC
	return

JuranCity_EventScript_Downtown7_3:
# 190 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown7_Text_2, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown8::
# 197 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown8_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_Downtown9::
# 201 "data/maps/JuranCity/scripts.pory"
	msgbox JuranCity_EventScript_Downtown9_Text_0, MSGBOX_NPC
	return


JuranCity_EventScript_TownSign_Text_0:
# 34 "data/maps/JuranCity/scripts.pory"
	.string "Juran City\n"
	.string "“Shop, stay, play.”$"

JuranCity_EventScript_CasinoFrontDoor_Text_0:
# 43 "data/maps/JuranCity/scripts.pory"
	.string "GRAND JURAN HOTEL & CASINO\n"
	.string "Opening soon.$"

JuranCity_EventScript_CasinoSideDoor_Text_0:
# 56 "data/maps/JuranCity/scripts.pory"
	.string "A steel door, with a card reader beside\n"
	.string "it. The guards are watching you read it.$"

JuranCity_EventScript_CasinoSideDoor_Text_1:
# 62 "data/maps/JuranCity/scripts.pory"
	.string "A steel door, with a card reader beside\n"
	.string "it. It wants a key card.$"

JuranCity_EventScript_CasinoSideDoor_Text_2:
# 66 "data/maps/JuranCity/scripts.pory"
	.string "The guards have gone, and left half a\n"
	.string "sandwich.\p"
	.string "Hold the Casino Key Card up to the\n"
	.string "reader?$"

JuranCity_EventScript_CasinoSideDoor_Text_3:
# 75 "data/maps/JuranCity/scripts.pory"
	.string "The light turns green. The door's open!$"

JuranCity_EventScript_CasinoGuard_Text_0:
# 82 "data/maps/JuranCity/scripts.pory"
	.string "Hotel staff only. I'm hotel staff. You\n"
	.string "can tell by the apron.$"

JuranCity_EventScript_Sign2_Text_0:
# 88 "data/maps/JuranCity/scripts.pory"
	.string "GRAND JURAN HOTEL & CASINO\n"
	.string "Now open, and fair to all.$"

JuranCity_EventScript_Npc1_Text_0:
# 95 "data/maps/JuranCity/scripts.pory"
	.string "Shops, hotels, casinos… Juran has it all.\n"
	.string "Even its own train line to Pokétopia!$"

JuranCity_EventScript_Npc2_Text_0:
# 101 "data/maps/JuranCity/scripts.pory"
	.string "I lost at the casino last night. Fair and\n"
	.string "square! It's a wonderful feeling.$"

JuranCity_EventScript_Npc2_Text_1:
# 104 "data/maps/JuranCity/scripts.pory"
	.string "I won big at the casino last night.\n"
	.string "Strange, though. The same fellows seem\l"
	.string "to win every night.$"

JuranCity_EventScript_Npc3_Text_0:
# 113 "data/maps/JuranCity/scripts.pory"
	.string "Some men in suits came by my stall\n"
	.string "asking for “protection money”. The big\l"
	.string "chains never get visits like that.$"

JuranCity_EventScript_Npc3_Text_1:
# 115 "data/maps/JuranCity/scripts.pory"
	.string "The men in suits didn't come this week. A\n"
	.string "policeman did! He had their ledger, with\l"
	.string "my stall in it and everything I ever paid\l"
	.string "them.\p"
	.string "He said it was you who found it.$"

JuranCity_EventScript_Npc3_Text_2:
# 116 "data/maps/JuranCity/scripts.pory"
	.string "I kept this under the counter, where\n"
	.string "they'd never look. I won't need to hide\l"
	.string "things there any more. Please, it's for\l"
	.string "you.$"

JuranCity_EventScript_Npc3_Text_3:
# 119 "data/maps/JuranCity/scripts.pory"
	.string "Your Bag's full! I'll keep it under the\n"
	.string "counter a little longer, then.$"

JuranCity_EventScript_Npc3_Text_4:
# 122 "data/maps/JuranCity/scripts.pory"
	.string "It's lucky with money. It must be. They\n"
	.string "never found it!$"

JuranCity_EventScript_Npc3_Text_5:
# 125 "data/maps/JuranCity/scripts.pory"
	.string "Nobody's asked me for “protection”\n"
	.string "since. What I make, I keep!$"

JuranCity_EventScript_Npc4_Text_0:
# 132 "data/maps/JuranCity/scripts.pory"
	.string "I'm taking the train to Pokétopia\n"
	.string "tomorrow. The night safari is supposed\l"
	.string "to be amazing!$"

JuranCity_EventScript_Npc5_Text_0:
# 138 "data/maps/JuranCity/scripts.pory"
	.string "They say the tables are honest now.\n"
	.string "You'll still lose, mind. Just honestly.$"

JuranCity_EventScript_Npc5_Text_1:
# 141 "data/maps/JuranCity/scripts.pory"
	.string "Keep your wallet close in Juran. Not\n"
	.string "everyone at the tables plays fair.$"

JuranCity_EventScript_OfficeDoor_Text_0:
# 147 "data/maps/JuranCity/scripts.pory"
	.string "It's locked. The brass plate lists forty\n"
	.string "companies, and not one of them says\l"
	.string "what it does.$"

JuranCity_EventScript_FlatsDoor_Text_0:
# 151 "data/maps/JuranCity/scripts.pory"
	.string "JURAN HEIGHTS\n"
	.string "Residents only. Please don't feed the\l"
	.string "Wingull.$"

JuranCity_EventScript_Downtown1_Text_0:
# 155 "data/maps/JuranCity/scripts.pory"
	.string "A gold dome, and lights all the way round\n"
	.string "the front. Nobody builds a hotel like\l"
	.string "that to go unnoticed.$"

JuranCity_EventScript_Downtown2_Text_0:
# 159 "data/maps/JuranCity/scripts.pory"
	.string "I was counting the floors of that\n"
	.string "tower, and lost my place at nine. So I\l"
	.string "started again. It's been a lovely\l"
	.string "morning.$"

JuranCity_EventScript_Downtown3_Text_0:
# 163 "data/maps/JuranCity/scripts.pory"
	.string "My mum works right at the top. She says\n"
	.string "the Wingull land on the big H and\l"
	.string "pretend they're helicopters.$"

JuranCity_EventScript_Downtown4_Text_0:
# 167 "data/maps/JuranCity/scripts.pory"
	.string "These streets were all market gardens\n"
	.string "once. Now the only thing that grows\l"
	.string "here is the rent.$"

JuranCity_EventScript_Downtown5_Text_0:
# 171 "data/maps/JuranCity/scripts.pory"
	.string "Downtown starts here. Mind where you're\n"
	.string "walking. Everybody's always looking up.$"

JuranCity_EventScript_Downtown6_Text_0:
# 176 "data/maps/JuranCity/scripts.pory"
	.string "Our lift only stops at the odd floors. I\n"
	.string "live on the fourth, so I'm really good at\l"
	.string "stairs!$"

JuranCity_EventScript_Downtown6_Text_1:
# 178 "data/maps/JuranCity/scripts.pory"
	.string "I carry our water up four floors. I've\n"
	.string "got bigger arms than my dad!$"

JuranCity_EventScript_Downtown6_Text_2:
# 180 "data/maps/JuranCity/scripts.pory"
	.string "The water only gets as far as the\n"
	.string "second floor. We live on the fourth!$"

JuranCity_EventScript_Downtown7_Text_0:
# 186 "data/maps/JuranCity/scripts.pory"
	.string "The hotel's steps are spotless. Mine are\n"
	.string "too, now. Come and look!$"

JuranCity_EventScript_Downtown7_Text_1:
# 188 "data/maps/JuranCity/scripts.pory"
	.string "It'll cost a fortune to rebuild, and for\n"
	.string "once nobody here minds paying.$"

JuranCity_EventScript_Downtown7_Text_2:
# 190 "data/maps/JuranCity/scripts.pory"
	.string "The hotel still washes its steps every\n"
	.string "day. It buys from Marlin Co.$"

JuranCity_EventScript_Downtown7_Text_3:
# 192 "data/maps/JuranCity/scripts.pory"
	.string "I hang my washing out at seven. By\n"
	.string "eight I know the whole block's business.$"

JuranCity_EventScript_Downtown8_Text_0:
# 197 "data/maps/JuranCity/scripts.pory"
	.string "The stall under Block 64 does the best\n"
	.string "kaya toast in Tosa. Don't tell the\l"
	.string "tourists.$"

JuranCity_EventScript_Downtown9_Text_0:
# 201 "data/maps/JuranCity/scripts.pory"
	.string "There's a lane between the towers, just\n"
	.string "beside the casino. Nobody hangs about\l"
	.string "down there for the view.$"
