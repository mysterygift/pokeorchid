ChanguCity_CityHall_1F_MapScripts::
	.byte 0


ChanguCity_CityHall_1F_EventScript_ClerkBirths::
# 10 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	lock
# 11 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_ClerkBirths_Text_0
# 12 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	release
	return


ChanguCity_CityHall_1F_EventScript_ClerkLicences::
# 16 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	lock
# 17 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_ClerkLicences_Text_0
# 18 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	release
	return


ChanguCity_CityHall_1F_EventScript_ClerkRates::
# 22 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	lock
# 23 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_PETITION
	goto_if_ge ChanguCity_CityHall_1F_EventScript_ClerkRates_4
ChanguCity_CityHall_1F_EventScript_ClerkRates_3:
# 26 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_ClerkRates_Text_1
ChanguCity_CityHall_1F_EventScript_ClerkRates_1:
# 28 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	release
	return

ChanguCity_CityHall_1F_EventScript_ClerkRates_2:
# 24 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_ClerkRates_Text_0
	goto ChanguCity_CityHall_1F_EventScript_ClerkRates_1

ChanguCity_CityHall_1F_EventScript_ClerkRates_4:
# 23 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_OPEN
	goto_if_lt ChanguCity_CityHall_1F_EventScript_ClerkRates_2
	goto ChanguCity_CityHall_1F_EventScript_ClerkRates_3


ChanguCity_CityHall_1F_EventScript_Kittens::
# 34 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_Kittens_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_1F_EventScript_WaterBill::
# 38 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_WaterBill_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_1F_EventScript_FishingLicence::
# 42 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_FishingLicence_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_1F_EventScript_Wedding::
# 46 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_Wedding_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_1F_EventScript_Errand::
# 50 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_Errand_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_1F_EventScript_LostBoot::
# 54 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_LostBoot_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_1F_EventScript_NoticeReader::
# 58 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_NoticeReader_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_1F_EventScript_Waiting::
# 62 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_Waiting_Text_0, MSGBOX_NPC
	return


ChanguCity_CityHall_1F_EventScript_Noticeboard::
# 68 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	goto_if_set FLAG_BADGE07_GET, ChanguCity_CityHall_1F_EventScript_Noticeboard_3
ChanguCity_CityHall_1F_EventScript_Noticeboard_2:
# 71 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_Noticeboard_Text_1, MSGBOX_SIGN
	return

ChanguCity_CityHall_1F_EventScript_Noticeboard_1:
# 69 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_Noticeboard_Text_0, MSGBOX_SIGN
	return

ChanguCity_CityHall_1F_EventScript_Noticeboard_3:
# 68 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	goto_if_unset FLAG_CITY_HALL_KEY_CARD, ChanguCity_CityHall_1F_EventScript_Noticeboard_1
	goto ChanguCity_CityHall_1F_EventScript_Noticeboard_2


ChanguCity_CityHall_1F_EventScript_Petition::
# 76 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	compare VAR_WATER_PLANT_STATE, WATER_PLANT_APPROVED
	goto_if_lt ChanguCity_CityHall_1F_EventScript_Petition_2
# 80 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	callnative WaterPetition_GetResult
# 81 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	compare VAR_RESULT, WATER_PETITION_REFUSED
	goto_if_eq ChanguCity_CityHall_1F_EventScript_Petition_4
# 84 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_Petition_Text_2, MSGBOX_SIGN
	return

ChanguCity_CityHall_1F_EventScript_Petition_2:
# 77 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_Petition_Text_0, MSGBOX_SIGN
	end

ChanguCity_CityHall_1F_EventScript_Petition_4:
# 82 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_Petition_Text_1, MSGBOX_SIGN
	return


ChanguCity_CityHall_1F_EventScript_Painting::
# 89 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_Painting_Text_0, MSGBOX_SIGN
	return


ChanguCity_CityHall_1F_EventScript_PortraitMayor::
# 93 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_PortraitMayor_Text_0, MSGBOX_SIGN
	return


ChanguCity_CityHall_1F_EventScript_PermitClerk::
# 99 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	lock
# 100 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	goto_if_set FLAG_SYS_GAME_CLEAR, ChanguCity_CityHall_1F_EventScript_PermitClerk_2
ChanguCity_CityHall_1F_EventScript_PermitClerk_1:
# 113 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_3
# 114 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	goto_if_set FLAG_SYS_FRONTIER_PASS, ChanguCity_CityHall_1F_EventScript_PermitClerk_5
# 119 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	message ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_8
# 120 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	waitmessage
# 121 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	dynmultichoice 0, 0, FALSE, 2, 0, DYN_MULTICHOICE_CB_NONE, ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_5, ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_7
# 122 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq ChanguCity_CityHall_1F_EventScript_PermitClerk_16
ChanguCity_CityHall_1F_EventScript_PermitClerk_4:
# 126 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	closemessage
# 127 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq ChanguCity_CityHall_1F_EventScript_PermitClerk_11
# 132 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	compare VAR_RESULT, 1
	goto_if_eq ChanguCity_CityHall_1F_EventScript_PermitClerk_12
# 138 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_11
ChanguCity_CityHall_1F_EventScript_PermitClerk_10:
# 140 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	release
	return

ChanguCity_CityHall_1F_EventScript_PermitClerk_2:
# 101 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	checkitem ITEM_IMPORT_LICENSE
# 102 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguCity_CityHall_1F_EventScript_PermitClerk_8
	goto ChanguCity_CityHall_1F_EventScript_PermitClerk_1

ChanguCity_CityHall_1F_EventScript_PermitClerk_5:
# 115 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	message ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_4
# 116 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	waitmessage
# 117 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	dynmultichoice 0, 0, FALSE, 3, 0, DYN_MULTICHOICE_CB_NONE, ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_5, ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_6, ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_7
	goto ChanguCity_CityHall_1F_EventScript_PermitClerk_4

ChanguCity_CityHall_1F_EventScript_PermitClerk_8:
# 103 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_0
# 104 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	giveitem ITEM_IMPORT_LICENSE
# 105 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq ChanguCity_CityHall_1F_EventScript_PermitClerk_19
# 110 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_2
	goto ChanguCity_CityHall_1F_EventScript_PermitClerk_1

ChanguCity_CityHall_1F_EventScript_PermitClerk_11:
# 128 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	fadescreen FADE_TO_BLACK
# 129 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	callnative CityHall_ShowPermit
# 130 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	waitstate
# 131 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_9
	goto ChanguCity_CityHall_1F_EventScript_PermitClerk_10

ChanguCity_CityHall_1F_EventScript_PermitClerk_12:
# 133 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	fadescreen FADE_TO_BLACK
# 134 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	callnative CityHall_ShowPass
# 135 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	waitstate
# 136 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_10
	goto ChanguCity_CityHall_1F_EventScript_PermitClerk_10

ChanguCity_CityHall_1F_EventScript_PermitClerk_16:
# 123 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	setvar VAR_RESULT, 2
	goto ChanguCity_CityHall_1F_EventScript_PermitClerk_4

ChanguCity_CityHall_1F_EventScript_PermitClerk_19:
# 106 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	msgbox ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_1
# 107 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	release
	end


ChanguCity_CityHall_1F_EventScript_ClerkBirths_Text_0:
# 11 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Window one: births, marriages, and new\n"
	.string "Trainers registering their first\l"
	.string "Pokémon.\p"
	.string "Please wait for your number to be\n"
	.string "called.$"

ChanguCity_CityHall_1F_EventScript_ClerkLicences_Text_0:
# 17 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Window two: licences. Fishing, hawker\n"
	.string "stalls, taxis, and anyone wanting to\l"
	.string "keep a Pokémon bigger than a Snorlax in\l"
	.string "a flat.$"

ChanguCity_CityHall_1F_EventScript_ClerkRates_Text_0:
# 24 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Window three: rates and water bills.\n"
	.string "Yes, the water limits are still on. No, I\l"
	.string "can't turn your tap back up.$"

ChanguCity_CityHall_1F_EventScript_ClerkRates_Text_1:
# 26 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Window three: rates and water bills. Pay\n"
	.string "before the end of the month, or I'll\l"
	.string "have to send you a very polite letter.$"

ChanguCity_CityHall_1F_EventScript_Kittens_Text_0:
# 34 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "My Skitty had five kittens. The clerk\n"
	.string "says they each need a form. I've only\l"
	.string "got four pens.$"

ChanguCity_CityHall_1F_EventScript_WaterBill_Text_0:
# 38 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "My water bill says I used a swimming\n"
	.string "pool's worth last month. I live alone\l"
	.string "with a Lotad!$"

ChanguCity_CityHall_1F_EventScript_FishingLicence_Text_0:
# 42 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "I've fished off Wavebreak for forty\n"
	.string "years, and now they want a licence. I'll\l"
	.string "get one, but I won't like it.$"

ChanguCity_CityHall_1F_EventScript_Wedding_Text_0:
# 46 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "We're getting married next month! I'm\n"
	.string "booking the room upstairs for the\l"
	.string "dinner. My fiancé is parking the car.$"

ChanguCity_CityHall_1F_EventScript_Errand_Text_0:
# 50 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Mum sent me to queue for her. I've been\n"
	.string "here since lunch. I think she's gone\l"
	.string "shopping.$"

ChanguCity_CityHall_1F_EventScript_LostBoot_Text_0:
# 54 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "I'm here for lost property. I left a boot\n"
	.string "on the train to Faber. Just the one.\l"
	.string "Don't ask.$"

ChanguCity_CityHall_1F_EventScript_NoticeReader_Text_0:
# 58 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "I read the noticeboard every week.\n"
	.string "Somebody's always lost a Pokémon, or\l"
	.string "found one.$"

ChanguCity_CityHall_1F_EventScript_Waiting_Text_0:
# 62 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "We're waiting for my dad. He's in the\n"
	.string "queue for something boring.$"

ChanguCity_CityHall_1F_EventScript_Noticeboard_Text_0:
# 69 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "TONIGHT, 3F: a dinner for the water\n"
	.string "fund. Guests by invitation. The public\l"
	.string "gallery is open as usual on 2F.$"

ChanguCity_CityHall_1F_EventScript_Noticeboard_Text_1:
# 71 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "LOST: a Zigzagoon, answers to\n"
	.string "“Biscuit”. FOUND: one boot, on the train\l"
	.string "from Faber. COUNCIL: Tuesdays, 2F, all\l"
	.string "welcome.$"

ChanguCity_CityHall_1F_EventScript_Petition_Text_0:
# 77 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "A gold frame on the wall. The card inside\n"
	.string "says it's being kept for the result of\l"
	.string "the water petition.$"

ChanguCity_CityHall_1F_EventScript_Petition_Text_1:
# 82 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "The water petition's result, framed. The\n"
	.string "vote didn't pass, and the signatures\l"
	.string "fill nine pages.$"

ChanguCity_CityHall_1F_EventScript_Petition_Text_2:
# 84 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "The water petition's result, framed. The\n"
	.string "vote passed: three wells. The\l"
	.string "signatures fill nine pages.$"

ChanguCity_CityHall_1F_EventScript_Painting_Text_0:
# 89 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "A painting lent by the museum in Corral\n"
	.string "City. Somebody has stuck a note on the\l"
	.string "frame: “Please don't touch.”$"

ChanguCity_CityHall_1F_EventScript_PortraitMayor_Text_0:
# 93 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "A portrait of the mayor of Changu,\n"
	.string "smiling as if there were no queue at all.$"

ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_0:
# 103 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Clerk: The new Champion, at my desk!\n"
	.string "Congratulations.\p"
	.string "One of the Champion's privileges is an\n"
	.string "Import License. Pokémon you catch on\l"
	.string "the Sevii Islands, or in Holon, may come\l"
	.string "home to Tosa with you.$"

ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_1:
# 106 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Clerk: Your bag's full. Come back when\n"
	.string "there's room, and I'll have it ready.$"

ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_2:
# 110 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Clerk: The Sailor at Wavebreak will ask\n"
	.string "to see it before you sail.$"

ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_3:
# 113 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Clerk: This is the Permit desk. I can\n"
	.string "look over your Trainer's Permit for you,\l"
	.string "and stamp it.$"

ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_4:
# 115 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Clerk: Which shall I look at?$"

ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_5:
# 117 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Permit$"

ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_6:
# 117 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Pass$"

ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_7:
# 117 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "No, thanks$"

ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_8:
# 119 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Clerk: Shall I look at your Permit?$"

ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_9:
# 131 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Clerk: All in order. Every badge where it\n"
	.string "should be.$"

ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_10:
# 136 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Clerk: Plenty of stamps. You do get\n"
	.string "about!$"

ChanguCity_CityHall_1F_EventScript_PermitClerk_Text_11:
# 138 "data/maps/ChanguCity_CityHall_1F/scripts.pory"
	.string "Clerk: Come back any time. We're open\n"
	.string "every day.$"
