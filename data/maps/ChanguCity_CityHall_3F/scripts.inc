ChanguCity_CityHall_3F_MapScripts::
# 12 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, ChanguCity_CityHall_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

ChanguCity_CityHall_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 13 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	goto_if_unset FLAG_BADGE07_GET, ChanguCity_CityHall_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 13 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	goto_if_set FLAG_CITY_HALL_KEY_CARD, ChanguCity_CityHall_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 20 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	call ChanguCity_CityHall_3F_EventScript_PlaceTycoons
	return

ChanguCity_CityHall_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 14 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	setflag FLAG_TEMP_1
# 15 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	setflag FLAG_TEMP_2
# 16 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	setflag FLAG_TEMP_3
# 17 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	setflag FLAG_TEMP_4
# 18 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	setflag FLAG_TEMP_5
	return


ChanguCity_CityHall_3F_EventScript_PlaceTycoons:
# 27 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	setvar VAR_0x8004, 3
# 28 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	callnative JuranCasino_GetState
# 29 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_GONE
	goto_if_ge ChanguCity_CityHall_3F_EventScript_PlaceTycoons_2
ChanguCity_CityHall_3F_EventScript_PlaceTycoons_1:
# 33 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	checktrainerflag TRAINER_PAK_LAST
	goto_if 1, ChanguCity_CityHall_3F_EventScript_PlaceTycoons_5
ChanguCity_CityHall_3F_EventScript_PlaceTycoons_4:
# 37 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	goto_if_set FLAG_TYCOON_CHOI_FINISHED, ChanguCity_CityHall_3F_EventScript_PlaceTycoons_8
ChanguCity_CityHall_3F_EventScript_PlaceTycoons_7:
	return

ChanguCity_CityHall_3F_EventScript_PlaceTycoons_2:
# 30 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	setflag FLAG_TEMP_3
# 31 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	subvar VAR_0x8004, 1
	goto ChanguCity_CityHall_3F_EventScript_PlaceTycoons_1

ChanguCity_CityHall_3F_EventScript_PlaceTycoons_5:
# 34 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	setflag FLAG_TEMP_4
# 35 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	subvar VAR_0x8004, 1
	goto ChanguCity_CityHall_3F_EventScript_PlaceTycoons_4

ChanguCity_CityHall_3F_EventScript_PlaceTycoons_8:
# 38 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	setflag FLAG_TEMP_5
# 39 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	subvar VAR_0x8004, 1
	goto ChanguCity_CityHall_3F_EventScript_PlaceTycoons_7


ChanguCity_CityHall_3F_EventScript_Quek::
# 47 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_ge ChanguCity_CityHall_3F_EventScript_Quek_1
# 50 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Quek_Text_1, MSGBOX_NPC
	return

ChanguCity_CityHall_3F_EventScript_Quek_1:
# 48 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Quek_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_3F_EventScript_Lee::
# 56 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	lock
# 57 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	faceplayer
# 58 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	buffertrainername STR_VAR_1, TRAINER_GRAND_TABLE
# 59 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	callnative JuranCasino_GetState
# 60 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_OPENED
	goto_if_ge ChanguCity_CityHall_3F_EventScript_Lee_2
# 65 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	callnative Allotment_GetTycoon
# 66 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_ACT_OFFER
	goto_if_ge ChanguCity_CityHall_3F_EventScript_Lee_5
# 68 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	goto_if_set FLAG_BURA_LEE_HAWKER_SCENE, ChanguCity_CityHall_3F_EventScript_Lee_6
# 71 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Lee_Text_3
ChanguCity_CityHall_3F_EventScript_Lee_4:
# 73 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_ge ChanguCity_CityHall_3F_EventScript_Lee_11
ChanguCity_CityHall_3F_EventScript_Lee_10:
# 76 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	release
	end

ChanguCity_CityHall_3F_EventScript_Lee_2:
# 61 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Lee_Text_0
# 62 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	release
	end

ChanguCity_CityHall_3F_EventScript_Lee_5:
# 67 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Lee_Text_1
	goto ChanguCity_CityHall_3F_EventScript_Lee_4

ChanguCity_CityHall_3F_EventScript_Lee_6:
# 69 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Lee_Text_2
	goto ChanguCity_CityHall_3F_EventScript_Lee_4

ChanguCity_CityHall_3F_EventScript_Lee_11:
# 74 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Lee_Text_4
	goto ChanguCity_CityHall_3F_EventScript_Lee_10


ChanguCity_CityHall_3F_EventScript_Pak::
# 82 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	lock
# 83 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	faceplayer
# 84 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	checktrainerflag TRAINER_TYCOON_PAK
	goto_if 1, ChanguCity_CityHall_3F_EventScript_Pak_2
# 87 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Pak_Text_1
ChanguCity_CityHall_3F_EventScript_Pak_1:
# 89 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	goto_if_set FLAG_TIMAH_BANK_UMBRELLA, ChanguCity_CityHall_3F_EventScript_Pak_7
ChanguCity_CityHall_3F_EventScript_Pak_5:
# 100 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	release
	end

ChanguCity_CityHall_3F_EventScript_Pak_2:
# 85 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Pak_Text_0
	goto ChanguCity_CityHall_3F_EventScript_Pak_1

ChanguCity_CityHall_3F_EventScript_Pak_6:
# 90 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Pak_Text_2
# 91 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	closemessage
# 92 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 93 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	message ChanguCity_CityHall_3F_EventScript_Pak_Text_3
# 94 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	waitmessage
# 95 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	waitfanfare
# 96 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	waitbuttonpress
# 97 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Pak_Text_4
# 98 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	setflag FLAG_TIMAH_BANK_UMBRELLA_BILL
	goto ChanguCity_CityHall_3F_EventScript_Pak_5

ChanguCity_CityHall_3F_EventScript_Pak_7:
# 89 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	goto_if_unset FLAG_TIMAH_BANK_UMBRELLA_BILL, ChanguCity_CityHall_3F_EventScript_Pak_6
	goto ChanguCity_CityHall_3F_EventScript_Pak_5


ChanguCity_CityHall_3F_EventScript_Choi::
# 106 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	lock
# 107 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	faceplayer
# 108 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	compare VAR_CHOI_STORY, CHOI_STORY_CHART
	goto_if_ge ChanguCity_CityHall_3F_EventScript_Choi_2
# 111 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_ge ChanguCity_CityHall_3F_EventScript_Choi_3
# 114 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Choi_Text_3
ChanguCity_CityHall_3F_EventScript_Choi_1:
# 116 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	release
	end

ChanguCity_CityHall_3F_EventScript_Choi_2:
# 109 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Choi_Text_0
# 110 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Choi_Text_1
	goto ChanguCity_CityHall_3F_EventScript_Choi_1

ChanguCity_CityHall_3F_EventScript_Choi_3:
# 112 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Choi_Text_2
	goto ChanguCity_CityHall_3F_EventScript_Choi_1


ChanguCity_CityHall_3F_EventScript_GuestTable::
# 121 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	call ChanguCity_CityHall_3F_EventScript_PlaceTycoons
# 122 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	switch VAR_0x8004
# 123 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	case 3, ChanguCity_CityHall_3F_EventScript_GuestTable_2
# 125 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	case 2, ChanguCity_CityHall_3F_EventScript_GuestTable_3
# 127 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	case 1, ChanguCity_CityHall_3F_EventScript_GuestTable_4
# 130 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_GuestTable_Text_3, MSGBOX_NPC
	return

ChanguCity_CityHall_3F_EventScript_GuestTable_2:
# 124 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_GuestTable_Text_0, MSGBOX_NPC
	return

ChanguCity_CityHall_3F_EventScript_GuestTable_3:
# 126 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_GuestTable_Text_1, MSGBOX_NPC
	return

ChanguCity_CityHall_3F_EventScript_GuestTable_4:
# 128 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_GuestTable_Text_2, MSGBOX_NPC
	return


ChanguCity_CityHall_3F_EventScript_GuestSpeech::
# 135 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_GuestSpeech_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_3F_EventScript_GuestFood::
# 139 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_GuestFood_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_3F_EventScript_Cook::
# 143 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Cook_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_3F_EventScript_Patron::
# 147 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	lock
# 148 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	faceplayer
# 149 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Patron_Text_0
# 150 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	closemessage
# 151 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
# 152 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	waitmovement 0
# 153 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	release
	return


ChanguCity_CityHall_3F_EventScript_KeyCard::
# 157 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	lock
# 158 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	checkitem ITEM_CARD_KEY
# 159 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq ChanguCity_CityHall_3F_EventScript_KeyCard_2
# 162 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_KeyCard_Text_1
# 163 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	giveitem ITEM_CARD_KEY
# 164 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguCity_CityHall_3F_EventScript_KeyCard_6
# 168 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_KeyCard_Text_2
ChanguCity_CityHall_3F_EventScript_KeyCard_1:
# 170 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	setflag FLAG_CITY_HALL_KEY_CARD
# 171 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	removeobject VAR_LAST_TALKED
# 172 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	release
	return

ChanguCity_CityHall_3F_EventScript_KeyCard_2:
# 160 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_KeyCard_Text_0
	goto ChanguCity_CityHall_3F_EventScript_KeyCard_1

ChanguCity_CityHall_3F_EventScript_KeyCard_6:
# 165 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	release
	end


ChanguCity_CityHall_3F_EventScript_Buffet::
# 178 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguCity_CityHall_3F_EventScript_Buffet_3
ChanguCity_CityHall_3F_EventScript_Buffet_2:
# 181 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Buffet_Text_1, MSGBOX_SIGN
	return

ChanguCity_CityHall_3F_EventScript_Buffet_1:
# 179 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Buffet_Text_0, MSGBOX_SIGN
	return

ChanguCity_CityHall_3F_EventScript_Buffet_3:
# 178 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	goto_if_unset FLAG_CITY_HALL_KEY_CARD, ChanguCity_CityHall_3F_EventScript_Buffet_1
	goto ChanguCity_CityHall_3F_EventScript_Buffet_2


ChanguCity_CityHall_3F_EventScript_Painting::
# 186 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Painting_Text_0, MSGBOX_SIGN
	return


ChanguCity_CityHall_3F_EventScript_Portrait::
# 190 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Portrait_Text_0, MSGBOX_SIGN
	return


ChanguCity_CityHall_3F_EventScript_Basins::
# 194 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Basins_Text_0, MSGBOX_SIGN
	return


ChanguCity_CityHall_3F_EventScript_Cubicle::
# 198 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Cubicle_Text_0, MSGBOX_SIGN
	return


ChanguCity_CityHall_3F_EventScript_Quek_Text_0:
# 48 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Quek: Thank you for coming! The taps\n"
	.string "are running again, but the fund still\l"
	.string "has the wells to fill in.\p"
	.string "Tonight pays for that, and for a great\n"
	.string "many forms.$"

ChanguCity_CityHall_3F_EventScript_Quek_Text_1:
# 50 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Quek: Thank you for coming! Tosa's\n"
	.string "going to need every drop of water it\l"
	.string "can get.\p"
	.string "Tonight pays for pumps, pipes, and a\n"
	.string "great many forms.$"

ChanguCity_CityHall_3F_EventScript_Lee_Text_0:
# 61 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "{STR_VAR_1}: Lovely evening. Lovely.\p"
	.string "My staff tell me somebody's been\n"
	.string "walking about in my back rooms. You\l"
	.string "wouldn't know anything about that. No.\l"
	.string "Of course you wouldn't.$"

ChanguCity_CityHall_3F_EventScript_Lee_Text_1:
# 67 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "{STR_VAR_1}: Pinestamp's finest, in\n"
	.string "a jacket! Every hotel in Tosa buys its\l"
	.string "water by the tanker now.\p"
	.string "So I've bought a whole table tonight,\n"
	.string "and I'd like a pump named after me. A\l"
	.string "small one will do. Near the front.$"

ChanguCity_CityHall_3F_EventScript_Lee_Text_2:
# 69 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "{STR_VAR_1}: The young one from my\n"
	.string "mother's stall! Every hotel in Tosa buys\l"
	.string "its water by the tanker now.\p"
	.string "So I've bought a whole table tonight,\n"
	.string "and I'd like a pump named after me. My\l"
	.string "mother says I should have bought a\l"
	.string "bucket.$"

ChanguCity_CityHall_3F_EventScript_Lee_Text_3:
# 71 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "{STR_VAR_1}: {STR_VAR_1}, of the\n"
	.string "Grand Juran Hotel. Every hotel in Tosa\l"
	.string "buys its water by the tanker now.\p"
	.string "So I've bought a whole table tonight,\n"
	.string "and I'd like a pump named after me. A\l"
	.string "small one will do. Near the front.$"

ChanguCity_CityHall_3F_EventScript_Lee_Text_4:
# 74 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "{STR_VAR_1}: The taps are running\n"
	.string "again, of course. So now it's only a\l"
	.string "party. I much prefer a party.$"

ChanguCity_CityHall_3F_EventScript_Pak_Text_0:
# 85 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Pak: We've met. In a counting room, I\n"
	.string "believe.\p"
	.string "Let's not mention it here. It's a charity\n"
	.string "dinner, and I've written a very large\l"
	.string "cheque.$"

ChanguCity_CityHall_3F_EventScript_Pak_Text_1:
# 87 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Pak: The fund keeps its account with my\n"
	.string "bank, the Tosa Mercantile. Every pump,\l"
	.string "every pipe and every form goes through\l"
	.string "my books.\p"
	.string "Water is a very reliable business.\n"
	.string "People always come back for more.$"

ChanguCity_CityHall_3F_EventScript_Pak_Text_2:
# 90 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Pak: Oh, and Timah City. One of my clerks\n"
	.string "lent you an umbrella, I believe. I've\l"
	.string "brought the bill.\p"
	.string "It's nothing personal. It's simply how\n"
	.string "money works.$"

ChanguCity_CityHall_3F_EventScript_Pak_Text_3:
# 93 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "“One umbrella, lent: ¥10. Interest:\n"
	.string "¥140.”\n"
	.string "There's a tiny abacus stamped in the\l"
	.string "corner.$"

ChanguCity_CityHall_3F_EventScript_Pak_Text_4:
# 97 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Pak: Pay it whenever you like. I never\n"
	.string "forget a debt, and nor will you.$"

ChanguCity_CityHall_3F_EventScript_Choi_Text_0:
# 109 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Choi: {PLAYER}! Everybody, this is the\n"
	.string "young Trainer who gave my old ship back\l"
	.string "to its captain. Wasn't that kind?$"

ChanguCity_CityHall_3F_EventScript_Choi_Text_1:
# 110 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Choi: …Smile. People are watching.\p"
	.string "I don't forget a face, and I don't\n"
	.string "forget what it cost me.$"

ChanguCity_CityHall_3F_EventScript_Choi_Text_2:
# 112 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Choi: Ah, the Trainer everybody's\n"
	.string "talking about! My ships carried Tosa's\l"
	.string "water while the plant was down. At cost,\l"
	.string "of course. A city should never go\l"
	.string "thirsty.\p"
	.string "You must come and dine aboard one of\n"
	.string "them. I'll send a car.$"

ChanguCity_CityHall_3F_EventScript_Choi_Text_3:
# 114 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Choi: Ah, the Trainer everybody's\n"
	.string "talking about! My ships have brought\l"
	.string "Tosa its water since the plant went. At\l"
	.string "cost, of course. A city should never go\l"
	.string "thirsty.\p"
	.string "You must come and dine aboard one of\n"
	.string "them. I'll send a car.$"

ChanguCity_CityHall_3F_EventScript_GuestTable_Text_0:
# 124 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Three Tycoons at one dinner! I've been\n"
	.string "trying to get a photo with one all night.$"

ChanguCity_CityHall_3F_EventScript_GuestTable_Text_1:
# 126 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Two Tycoons at one dinner! I've been\n"
	.string "trying to get a photo with one all night.$"

ChanguCity_CityHall_3F_EventScript_GuestTable_Text_2:
# 128 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "There's a Tycoon at the next table! I've\n"
	.string "been trying to get a photo with him all\l"
	.string "night.$"

ChanguCity_CityHall_3F_EventScript_GuestTable_Text_3:
# 130 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "They said there'd be Tycoons tonight.\n"
	.string "I've looked under every table.$"

ChanguCity_CityHall_3F_EventScript_GuestSpeech_Text_0:
# 135 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "There'll be speeches after the dessert.\n"
	.string "I've sat through enough of them to\l"
	.string "know when to leave.$"

ChanguCity_CityHall_3F_EventScript_GuestFood_Text_0:
# 139 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "The satay's gone already. It's always\n"
	.string "the satay.$"

ChanguCity_CityHall_3F_EventScript_Cook_Text_0:
# 143 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Help yourself! Every plate tonight is in\n"
	.string "aid of the water fund, so have two.$"

ChanguCity_CityHall_3F_EventScript_Patron_Text_0:
# 149 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Huh? I was just… washing my hands.\n"
	.string "Lovely evening. Must dash. Busy night\l"
	.string "at the tables.$"

ChanguCity_CityHall_3F_EventScript_KeyCard_Text_0:
# 160 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "A key card on the floor by the basins.\n"
	.string "“Grand Juran Hotel & Casino”, the same\l"
	.string "as yours.\p"
	.string "You hand it in to the cook on your way\n"
	.string "out.$"

ChanguCity_CityHall_3F_EventScript_KeyCard_Text_1:
# 162 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Something's been dropped by the basins.$"

ChanguCity_CityHall_3F_EventScript_KeyCard_Text_2:
# 168 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "“Grand Juran Hotel & Casino.”\n"
	.string "The man by the mirror said something\l"
	.string "about the tables…$"

ChanguCity_CityHall_3F_EventScript_Buffet_Text_0:
# 179 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Rice, satay, chilli crab and a very tall\n"
	.string "jelly. A card says “In aid of the water\l"
	.string "fund”.$"

ChanguCity_CityHall_3F_EventScript_Buffet_Text_1:
# 181 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "A long table with a white cloth. It's\n"
	.string "booked for a wedding next month.$"

ChanguCity_CityHall_3F_EventScript_Painting_Text_0:
# 186 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "A painting of the old harbour at Tosa\n"
	.string "Port, before the cranes came.$"

ChanguCity_CityHall_3F_EventScript_Portrait_Text_0:
# 190 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "A portrait of the mayor who built City\n"
	.string "Hall. He's pointing at the ceiling, very\l"
	.string "proudly.$"

ChanguCity_CityHall_3F_EventScript_Basins_Text_0:
# 194 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Two basins and a big mirror. The taps\n"
	.string "turn off by themselves, to save water.$"

ChanguCity_CityHall_3F_EventScript_Cubicle_Text_0:
# 198 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "A cubicle. It's free.$"
