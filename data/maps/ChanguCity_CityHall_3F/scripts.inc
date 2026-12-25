ChanguCity_CityHall_3F_MapScripts::
# 10 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, ChanguCity_CityHall_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

ChanguCity_CityHall_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 11 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	goto_if_unset FLAG_BADGE07_GET, ChanguCity_CityHall_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
# 11 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	goto_if_set FLAG_CITY_HALL_KEY_CARD, ChanguCity_CityHall_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

ChanguCity_CityHall_3F_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 12 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	setflag FLAG_TEMP_1
# 13 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	setflag FLAG_TEMP_2
	return


ChanguCity_CityHall_3F_EventScript_Quek::
# 21 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Quek_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_3F_EventScript_Lee::
# 25 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Lee_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_3F_EventScript_Pak::
# 29 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Pak_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_3F_EventScript_Choi::
# 33 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Choi_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_3F_EventScript_GuestTable::
# 37 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_GuestTable_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_3F_EventScript_GuestSpeech::
# 41 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_GuestSpeech_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_3F_EventScript_GuestFood::
# 45 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_GuestFood_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_3F_EventScript_Cook::
# 49 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Cook_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_3F_EventScript_Patron::
# 53 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	lock
# 54 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	faceplayer
# 55 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Patron_Text_0
# 56 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	closemessage
# 57 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	applymovement VAR_LAST_TALKED, Common_Movement_FaceOriginalDirection
# 58 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	waitmovement 0
# 59 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	release
	return


ChanguCity_CityHall_3F_EventScript_KeyCard::
# 63 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	lock
# 64 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	checkitem ITEM_CARD_KEY
# 65 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq ChanguCity_CityHall_3F_EventScript_KeyCard_2
# 68 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_KeyCard_Text_1
# 69 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	giveitem ITEM_CARD_KEY
# 70 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguCity_CityHall_3F_EventScript_KeyCard_6
# 74 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_KeyCard_Text_2
ChanguCity_CityHall_3F_EventScript_KeyCard_1:
# 76 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	setflag FLAG_CITY_HALL_KEY_CARD
# 77 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	removeobject VAR_LAST_TALKED
# 78 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	release
	return

ChanguCity_CityHall_3F_EventScript_KeyCard_2:
# 66 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_KeyCard_Text_0
	goto ChanguCity_CityHall_3F_EventScript_KeyCard_1

ChanguCity_CityHall_3F_EventScript_KeyCard_6:
# 71 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	release
	end


ChanguCity_CityHall_3F_EventScript_Buffet::
# 84 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguCity_CityHall_3F_EventScript_Buffet_3
ChanguCity_CityHall_3F_EventScript_Buffet_2:
# 87 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Buffet_Text_1, MSGBOX_SIGN
	return

ChanguCity_CityHall_3F_EventScript_Buffet_1:
# 85 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Buffet_Text_0, MSGBOX_SIGN
	return

ChanguCity_CityHall_3F_EventScript_Buffet_3:
# 84 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	goto_if_unset FLAG_CITY_HALL_KEY_CARD, ChanguCity_CityHall_3F_EventScript_Buffet_1
	goto ChanguCity_CityHall_3F_EventScript_Buffet_2


ChanguCity_CityHall_3F_EventScript_Painting::
# 92 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Painting_Text_0, MSGBOX_SIGN
	return


ChanguCity_CityHall_3F_EventScript_Portrait::
# 96 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Portrait_Text_0, MSGBOX_SIGN
	return


ChanguCity_CityHall_3F_EventScript_Basins::
# 100 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Basins_Text_0, MSGBOX_SIGN
	return


ChanguCity_CityHall_3F_EventScript_Cubicle::
# 104 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	msgbox ChanguCity_CityHall_3F_EventScript_Cubicle_Text_0, MSGBOX_SIGN
	return


ChanguCity_CityHall_3F_EventScript_Quek_Text_0:
# 21 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Quek: Thank you for coming! Tosa's\n"
	.string "going to need every drop of water it\l"
	.string "can get.\p"
	.string "Tonight pays for pumps, pipes, and a\n"
	.string "great many forms.$"

ChanguCity_CityHall_3F_EventScript_Lee_Text_0:
# 25 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Lee: Every hotel in Tosa needs water.\n"
	.string "I've bought a whole table, and I expect\l"
	.string "to be thanked for it.$"

ChanguCity_CityHall_3F_EventScript_Pak_Text_0:
# 29 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Pak: The fund keeps its account with my\n"
	.string "bank, naturally. I like to see a cheque\l"
	.string "written in person.$"

ChanguCity_CityHall_3F_EventScript_Choi_Text_0:
# 33 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Choi: When the taps run dry, ships bring\n"
	.string "the water. I came to see who's paying\l"
	.string "for them.$"

ChanguCity_CityHall_3F_EventScript_GuestTable_Text_0:
# 37 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Three Tycoons at one dinner! I've been\n"
	.string "trying to get a photo with one all night.$"

ChanguCity_CityHall_3F_EventScript_GuestSpeech_Text_0:
# 41 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "There'll be speeches after the dessert.\n"
	.string "I've sat through enough of them to\l"
	.string "know when to leave.$"

ChanguCity_CityHall_3F_EventScript_GuestFood_Text_0:
# 45 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "The satay's gone already. It's always\n"
	.string "the satay.$"

ChanguCity_CityHall_3F_EventScript_Cook_Text_0:
# 49 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Help yourself! Every plate tonight is in\n"
	.string "aid of the water fund, so have two.$"

ChanguCity_CityHall_3F_EventScript_Patron_Text_0:
# 55 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Huh? I was just… washing my hands.\n"
	.string "Lovely evening. Must dash. Busy night\l"
	.string "at the tables.$"

ChanguCity_CityHall_3F_EventScript_KeyCard_Text_0:
# 66 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "A key card on the floor by the basins.\n"
	.string "“Grand Juran Hotel & Casino”, the same\l"
	.string "as yours.\p"
	.string "You hand it in to the cook on your way\n"
	.string "out.$"

ChanguCity_CityHall_3F_EventScript_KeyCard_Text_1:
# 68 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Something's been dropped by the basins.$"

ChanguCity_CityHall_3F_EventScript_KeyCard_Text_2:
# 74 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "“Grand Juran Hotel & Casino.”\n"
	.string "The man by the mirror said something\l"
	.string "about the tables…$"

ChanguCity_CityHall_3F_EventScript_Buffet_Text_0:
# 85 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Rice, satay, chilli crab and a very tall\n"
	.string "jelly. A card says “In aid of the water\l"
	.string "fund”.$"

ChanguCity_CityHall_3F_EventScript_Buffet_Text_1:
# 87 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "A long table with a white cloth. It's\n"
	.string "booked for a wedding next month.$"

ChanguCity_CityHall_3F_EventScript_Painting_Text_0:
# 92 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "A painting of the old harbour at Tosa\n"
	.string "Port, before the cranes came.$"

ChanguCity_CityHall_3F_EventScript_Portrait_Text_0:
# 96 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "A portrait of the mayor who built City\n"
	.string "Hall. He's pointing at the ceiling, very\l"
	.string "proudly.$"

ChanguCity_CityHall_3F_EventScript_Basins_Text_0:
# 100 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "Two basins and a big mirror. The taps\n"
	.string "turn off by themselves, to save water.$"

ChanguCity_CityHall_3F_EventScript_Cubicle_Text_0:
# 104 "data/maps/ChanguCity_CityHall_3F/scripts.pory"
	.string "A cubicle. It's free.$"
