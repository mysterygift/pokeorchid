JuranCasino_MapScripts::
# 8 "data/maps/JuranCasino/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, JuranCasino_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

JuranCasino_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 9 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_SetPeople
# 10 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge JuranCasino_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

JuranCasino_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 11 "data/maps/JuranCasino/scripts.pory"
	setmaplayoutindex LAYOUT_JURAN_CASINO_OPEN
	return


JuranCasino_EventScript_SetPeople::
# 18 "data/maps/JuranCasino/scripts.pory"
	callnative JuranCasino_GetState
# 19 "data/maps/JuranCasino/scripts.pory"
	setflag FLAG_TEMP_3
# 20 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_SHELLY
	goto_if_ge JuranCasino_EventScript_SetPeople_2
JuranCasino_EventScript_SetPeople_1:
# 23 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_GONE
	goto_if_ge JuranCasino_EventScript_SetPeople_5
JuranCasino_EventScript_SetPeople_4:
# 26 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge JuranCasino_EventScript_SetPeople_8
JuranCasino_EventScript_SetPeople_7:
	return

JuranCasino_EventScript_SetPeople_2:
# 21 "data/maps/JuranCasino/scripts.pory"
	setflag FLAG_TEMP_1
	goto JuranCasino_EventScript_SetPeople_1

JuranCasino_EventScript_SetPeople_5:
# 24 "data/maps/JuranCasino/scripts.pory"
	setflag FLAG_TEMP_2
	goto JuranCasino_EventScript_SetPeople_4

JuranCasino_EventScript_SetPeople_8:
# 27 "data/maps/JuranCasino/scripts.pory"
	clearflag FLAG_TEMP_3
	goto JuranCasino_EventScript_SetPeople_7


JuranCasino_EventScript_Grunt::
# 35 "data/maps/JuranCasino/scripts.pory"
	trainerbattle_single TRAINER_JURAN_CASINO_FLOOR_GRUNT, JuranCasino_Text_GruntIntro, JuranCasino_Text_GruntDefeat
# 36 "data/maps/JuranCasino/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, JuranCasino_EventScript_Grunt_1
# 39 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_Grunt_Text_1, MSGBOX_AUTOCLOSE
	return

JuranCasino_EventScript_Grunt_1:
# 37 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_Grunt_Text_0, MSGBOX_AUTOCLOSE
	return


JuranCasino_EventScript_Suit::
# 47 "data/maps/JuranCasino/scripts.pory"
	trainerbattle_single TRAINER_JURAN_CASINO_FLOOR_SUIT, JuranCasino_Text_SuitIntro, JuranCasino_Text_SuitDefeat
# 48 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_Suit_Text_0, MSGBOX_AUTOCLOSE
	return


JuranCasino_EventScript_WinnerSlots::
# 57 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_WinnerSlots_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_WinnerBank::
# 61 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_WinnerBank_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_WinnerDice::
# 65 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_WinnerDice_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_WinnerPoker::
# 69 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_WinnerPoker_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_WinnerCards::
# 73 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_WinnerCards_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_Barman::
# 77 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_Barman_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_Cashier::
# 81 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_Cashier_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_HonestBarman::
# 87 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_HonestBarman_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_PokerGuest::
# 91 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_PokerGuest_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_SlotsGuest::
# 95 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_SlotsGuest_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_KitchenBuyer::
# 100 "data/maps/JuranCasino/scripts.pory"
	lock
# 101 "data/maps/JuranCasino/scripts.pory"
	faceplayer
# 102 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_KITCHEN
# 103 "data/maps/JuranCasino/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 104 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq JuranCasino_EventScript_KitchenBuyer_2
# 109 "data/maps/JuranCasino/scripts.pory"
	message JuranCasino_EventScript_KitchenBuyer_Text_1
# 110 "data/maps/JuranCasino/scripts.pory"
	waitmessage
# 111 "data/maps/JuranCasino/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
# 112 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_KitchenBuyer_Text_2
# 113 "data/maps/JuranCasino/scripts.pory"
	release
	end

JuranCasino_EventScript_KitchenBuyer_2:
# 105 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_KitchenBuyer_Text_0
# 106 "data/maps/JuranCasino/scripts.pory"
	release
	end


JuranCasino_EventScript_CheckGame:
# 120 "data/maps/JuranCasino/scripts.pory"
	callnative JuranCasino_GetState
# 121 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_lt JuranCasino_EventScript_CheckGame_2
# 130 "data/maps/JuranCasino/scripts.pory"
	checkitem ITEM_COIN_CASE
# 131 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq JuranCasino_EventScript_CheckGame_5
	return

JuranCasino_EventScript_CheckGame_2:
# 122 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_GONE
	goto_if_ge JuranCasino_EventScript_CheckGame_8
# 125 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_CheckGame_Text_1
JuranCasino_EventScript_CheckGame_7:
# 127 "data/maps/JuranCasino/scripts.pory"
	releaseall
	end

JuranCasino_EventScript_CheckGame_5:
# 132 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_CheckGame_Text_2
# 133 "data/maps/JuranCasino/scripts.pory"
	releaseall
	end

JuranCasino_EventScript_CheckGame_8:
# 123 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_CheckGame_Text_0
	goto JuranCasino_EventScript_CheckGame_7


JuranCasino_EventScript_PlaySlots:
# 140 "data/maps/JuranCasino/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 141 "data/maps/JuranCasino/scripts.pory"
	specialvar VAR_RESULT, GetSlotMachineId
# 142 "data/maps/JuranCasino/scripts.pory"
	playslotmachine VAR_RESULT
# 143 "data/maps/JuranCasino/scripts.pory"
	releaseall
	end


JuranCasino_EventScript_Slots0::
# 148 "data/maps/JuranCasino/scripts.pory"
	lockall
# 149 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 150 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 0
# 151 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots1::
# 155 "data/maps/JuranCasino/scripts.pory"
	lockall
# 156 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 157 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 1
# 158 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots2::
# 162 "data/maps/JuranCasino/scripts.pory"
	lockall
# 163 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 164 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 2
# 165 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots3::
# 169 "data/maps/JuranCasino/scripts.pory"
	lockall
# 170 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 171 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 3
# 172 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots4::
# 176 "data/maps/JuranCasino/scripts.pory"
	lockall
# 177 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 178 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 4
# 179 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots5::
# 183 "data/maps/JuranCasino/scripts.pory"
	lockall
# 184 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 185 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 5
# 186 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots6::
# 190 "data/maps/JuranCasino/scripts.pory"
	lockall
# 191 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 192 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 6
# 193 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots7::
# 197 "data/maps/JuranCasino/scripts.pory"
	lockall
# 198 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 199 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 7
# 200 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots8::
# 204 "data/maps/JuranCasino/scripts.pory"
	lockall
# 205 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 206 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 8
# 207 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots9::
# 211 "data/maps/JuranCasino/scripts.pory"
	lockall
# 212 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 213 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 9
# 214 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots10::
# 218 "data/maps/JuranCasino/scripts.pory"
	lockall
# 219 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 220 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 10
# 221 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots11::
# 225 "data/maps/JuranCasino/scripts.pory"
	lockall
# 226 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 227 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 11
# 228 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Roulette::
# 232 "data/maps/JuranCasino/scripts.pory"
	lockall
# 233 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 234 "data/maps/JuranCasino/scripts.pory"
	releaseall
# 235 "data/maps/JuranCasino/scripts.pory"
	goto Roulette_EventScript_Table1
	return


JuranCasino_EventScript_Poker::
# 239 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_Poker_Text_0, MSGBOX_SIGN
	return


JuranCasino_EventScript_FrontDoors::
# 243 "data/maps/JuranCasino/scripts.pory"
	callnative JuranCasino_GetState
# 244 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_lt JuranCasino_EventScript_FrontDoors_2
JuranCasino_EventScript_FrontDoors_1:
	end

JuranCasino_EventScript_FrontDoors_2:
# 245 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_FrontDoors_Text_0, MSGBOX_SIGN
	goto JuranCasino_EventScript_FrontDoors_1


JuranCasino_EventScript_Grunt_Text_0:
# 37 "data/maps/JuranCasino/scripts.pory"
	.string "Team Torrent? There isn't one. I stayed\n"
	.string "for the pay.$"

JuranCasino_EventScript_Grunt_Text_1:
# 39 "data/maps/JuranCasino/scripts.pory"
	.string "You should have seen us at the market,\n"
	.string "in those aprons! I'm never selling\l"
	.string "another cabbage.$"

JuranCasino_EventScript_Suit_Text_0:
# 48 "data/maps/JuranCasino/scripts.pory"
	.string "Behind the curtain? More machines. One\n"
	.string "of them's a bit special. You didn't hear\l"
	.string "that from me.$"

JuranCasino_EventScript_WinnerSlots_Text_0:
# 57 "data/maps/JuranCasino/scripts.pory"
	.string "Seven, seven, seven. I'd stop, but I'm\n"
	.string "paid by the hour.$"

JuranCasino_EventScript_WinnerBank_Text_0:
# 61 "data/maps/JuranCasino/scripts.pory"
	.string "I win here every night! So does he. So\n"
	.string "does he, over there. What are the\l"
	.string "chances?$"

JuranCasino_EventScript_WinnerDice_Text_0:
# 65 "data/maps/JuranCasino/scripts.pory"
	.string "Big. It's always Big. They told me it\n"
	.string "would be.$"

JuranCasino_EventScript_WinnerPoker_Text_0:
# 69 "data/maps/JuranCasino/scripts.pory"
	.string "Everyone at this table works here. It\n"
	.string "does take the fun out of bluffing.$"

JuranCasino_EventScript_WinnerCards_Text_0:
# 73 "data/maps/JuranCasino/scripts.pory"
	.string "When the visitors come, I win, and then\n"
	.string "they all want a go. That's the whole job.$"

JuranCasino_EventScript_Barman_Text_0:
# 77 "data/maps/JuranCasino/scripts.pory"
	.string "I only pour the drinks. I've never seen\n"
	.string "you, and you've never seen me.$"

JuranCasino_EventScript_Cashier_Text_0:
# 81 "data/maps/JuranCasino/scripts.pory"
	.string "We're shut. Until we open, the money\n"
	.string "only goes the one way. Through the\l"
	.string "curtain, and into the back.$"

JuranCasino_EventScript_HonestBarman_Text_0:
# 87 "data/maps/JuranCasino/scripts.pory"
	.string "New owners, new glasses, same barman.\n"
	.string "What can I get you? Soda Pop, I think.\l"
	.string "You look about ten.$"

JuranCasino_EventScript_PokerGuest_Text_0:
# 91 "data/maps/JuranCasino/scripts.pory"
	.string "Four strangers and a fair pack of\n"
	.string "cards. I've lost three hands in a row,\l"
	.string "and I've never been happier!$"

JuranCasino_EventScript_SlotsGuest_Text_0:
# 95 "data/maps/JuranCasino/scripts.pory"
	.string "This one paid out, and then it didn't.\n"
	.string "That's how you know it's honest.$"

JuranCasino_EventScript_KitchenBuyer_Text_0:
# 105 "data/maps/JuranCasino/scripts.pory"
	.string "I run the hotel's kitchen. Everything on\n"
	.string "the menu comes from Pinestamp now, and\l"
	.string "I pay a quarter over the market.\p"
	.string "I take six things in all from one market\n"
	.string "to the next, anything you can eat. Come\l"
	.string "back when you've something for me!$"

JuranCasino_EventScript_KitchenBuyer_Text_1:
# 109 "data/maps/JuranCasino/scripts.pory"
	.string "Pinestamp's grower! The kitchen's\n"
	.string "waiting. Anything you can eat, a quarter\l"
	.string "over the market. What have you\l"
	.string "brought?$"

JuranCasino_EventScript_KitchenBuyer_Text_2:
# 112 "data/maps/JuranCasino/scripts.pory"
	.string "It'll be on somebody's plate tonight.$"

JuranCasino_EventScript_CheckGame_Text_0:
# 123 "data/maps/JuranCasino/scripts.pory"
	.string "It's switched off. There's a police\n"
	.string "notice stuck to it.$"

JuranCasino_EventScript_CheckGame_Text_1:
# 125 "data/maps/JuranCasino/scripts.pory"
	.string "You'd only lose. Everybody here who\n"
	.string "isn't on the payroll does.$"

JuranCasino_EventScript_CheckGame_Text_2:
# 132 "data/maps/JuranCasino/scripts.pory"
	.string "You can't play without a Coin Case.$"

JuranCasino_EventScript_Poker_Text_0:
# 239 "data/maps/JuranCasino/scripts.pory"
	.string "It's a private game.$"

JuranCasino_EventScript_FrontDoors_Text_0:
# 245 "data/maps/JuranCasino/scripts.pory"
	.string "The front doors are bolted from the\n"
	.string "inside. “Opening soon”, says the sign.\l"
	.string "It's been saying it for years.$"

JuranCasino_Text_GruntIntro::
# 43 "data/maps/JuranCasino/scripts.pory"
	.string "Where did you get that key card? We're\n"
	.string "not open. Not to you!$"

JuranCasino_Text_GruntDefeat::
# 44 "data/maps/JuranCasino/scripts.pory"
	.string "That wasn't in the job description.$"

JuranCasino_Text_SuitIntro::
# 51 "data/maps/JuranCasino/scripts.pory"
	.string "Members only past the curtain. And\n"
	.string "we've stopped taking members.$"

JuranCasino_Text_SuitDefeat::
# 52 "data/maps/JuranCasino/scripts.pory"
	.string "I'll have to put that on expenses.$"
