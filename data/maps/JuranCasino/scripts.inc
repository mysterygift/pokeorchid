JuranCasino_MapScripts::
# 8 "data/maps/JuranCasino/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, JuranCasino_MapScripts_MAP_SCRIPT_ON_TRANSITION
# 15 "data/maps/JuranCasino/scripts.pory"
	map_script MAP_SCRIPT_ON_FRAME_TABLE, JuranCasino_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE
	.byte 0

JuranCasino_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 9 "data/maps/JuranCasino/scripts.pory"
	call Casino_EventScript_SetOldMan
# 10 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_SetPeople
# 11 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge JuranCasino_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

JuranCasino_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 12 "data/maps/JuranCasino/scripts.pory"
	setmaplayoutindex LAYOUT_JURAN_CASINO_OPEN
	return

JuranCasino_MapScripts_MAP_SCRIPT_ON_FRAME_TABLE:
# 16 "data/maps/JuranCasino/scripts.pory"
	map_script_2 VAR_TEMP_4, 1, Casino_EventScript_OldManScene
	.2byte 0


JuranCasino_EventScript_SetPeople::
# 22 "data/maps/JuranCasino/scripts.pory"
	callnative JuranCasino_GetState
# 23 "data/maps/JuranCasino/scripts.pory"
	setflag FLAG_TEMP_3
# 24 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_SHELLY
	goto_if_ge JuranCasino_EventScript_SetPeople_2
JuranCasino_EventScript_SetPeople_1:
# 27 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_GONE
	goto_if_ge JuranCasino_EventScript_SetPeople_5
JuranCasino_EventScript_SetPeople_4:
# 30 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_ge JuranCasino_EventScript_SetPeople_8
JuranCasino_EventScript_SetPeople_7:
	return

JuranCasino_EventScript_SetPeople_2:
# 25 "data/maps/JuranCasino/scripts.pory"
	setflag FLAG_TEMP_1
	goto JuranCasino_EventScript_SetPeople_1

JuranCasino_EventScript_SetPeople_5:
# 28 "data/maps/JuranCasino/scripts.pory"
	setflag FLAG_TEMP_2
	goto JuranCasino_EventScript_SetPeople_4

JuranCasino_EventScript_SetPeople_8:
# 31 "data/maps/JuranCasino/scripts.pory"
	clearflag FLAG_TEMP_3
	goto JuranCasino_EventScript_SetPeople_7


JuranCasino_EventScript_Grunt::
# 39 "data/maps/JuranCasino/scripts.pory"
	trainerbattle_single TRAINER_JURAN_CASINO_FLOOR_GRUNT, JuranCasino_Text_GruntIntro, JuranCasino_Text_GruntDefeat
# 40 "data/maps/JuranCasino/scripts.pory"
	goto_if_set FLAG_TEAM_TORRENT_FINISHED, JuranCasino_EventScript_Grunt_1
# 43 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_Grunt_Text_1, MSGBOX_AUTOCLOSE
	return

JuranCasino_EventScript_Grunt_1:
# 41 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_Grunt_Text_0, MSGBOX_AUTOCLOSE
	return


JuranCasino_EventScript_Suit::
# 51 "data/maps/JuranCasino/scripts.pory"
	trainerbattle_single TRAINER_JURAN_CASINO_FLOOR_SUIT, JuranCasino_Text_SuitIntro, JuranCasino_Text_SuitDefeat
# 52 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_Suit_Text_0, MSGBOX_AUTOCLOSE
	return


JuranCasino_EventScript_WinnerSlots::
# 61 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_WinnerSlots_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_WinnerBank::
# 65 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_WinnerBank_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_WinnerDice::
# 69 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_WinnerDice_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_WinnerPoker::
# 73 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_WinnerPoker_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_WinnerCards::
# 77 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_WinnerCards_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_Barman::
# 81 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_Barman_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_Cashier::
# 85 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_Cashier_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_HonestBarman::
# 91 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_HonestBarman_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_PokerGuest::
# 95 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_PokerGuest_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_SlotsGuest::
# 99 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_SlotsGuest_Text_0, MSGBOX_NPC
	return


JuranCasino_EventScript_KitchenBuyer::
# 104 "data/maps/JuranCasino/scripts.pory"
	lock
# 105 "data/maps/JuranCasino/scripts.pory"
	faceplayer
# 106 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_BUYER_KITCHEN
# 107 "data/maps/JuranCasino/scripts.pory"
	callnative Allotment_CountGoodsToSell
# 108 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, 0
	goto_if_eq JuranCasino_EventScript_KitchenBuyer_2
# 113 "data/maps/JuranCasino/scripts.pory"
	message JuranCasino_EventScript_KitchenBuyer_Text_1
# 114 "data/maps/JuranCasino/scripts.pory"
	waitmessage
# 115 "data/maps/JuranCasino/scripts.pory"
	call PinestampAllotments_EventScript_SellGoods
# 116 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_KitchenBuyer_Text_2
# 117 "data/maps/JuranCasino/scripts.pory"
	release
	end

JuranCasino_EventScript_KitchenBuyer_2:
# 109 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_KitchenBuyer_Text_0
# 110 "data/maps/JuranCasino/scripts.pory"
	release
	end


JuranCasino_EventScript_CheckGame:
# 124 "data/maps/JuranCasino/scripts.pory"
	callnative JuranCasino_GetState
# 125 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_lt JuranCasino_EventScript_CheckGame_2
# 134 "data/maps/JuranCasino/scripts.pory"
	checkitem ITEM_COIN_CASE
# 135 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq JuranCasino_EventScript_CheckGame_5
	return

JuranCasino_EventScript_CheckGame_2:
# 126 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_GONE
	goto_if_ge JuranCasino_EventScript_CheckGame_8
# 129 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_CheckGame_Text_1
JuranCasino_EventScript_CheckGame_7:
# 131 "data/maps/JuranCasino/scripts.pory"
	releaseall
	end

JuranCasino_EventScript_CheckGame_5:
# 136 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_CheckGame_Text_2
# 137 "data/maps/JuranCasino/scripts.pory"
	releaseall
	end

JuranCasino_EventScript_CheckGame_8:
# 127 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_CheckGame_Text_0
	goto JuranCasino_EventScript_CheckGame_7


JuranCasino_EventScript_PlaySlots:
# 144 "data/maps/JuranCasino/scripts.pory"
	copyvar VAR_0x8004, VAR_0x8009
# 145 "data/maps/JuranCasino/scripts.pory"
	specialvar VAR_RESULT, GetSlotMachineId
# 146 "data/maps/JuranCasino/scripts.pory"
	playslotmachine VAR_RESULT
# 147 "data/maps/JuranCasino/scripts.pory"
	releaseall
	end


JuranCasino_EventScript_Slots0::
# 152 "data/maps/JuranCasino/scripts.pory"
	lockall
# 153 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 154 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 0
# 155 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots1::
# 159 "data/maps/JuranCasino/scripts.pory"
	lockall
# 160 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 161 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 1
# 162 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots2::
# 166 "data/maps/JuranCasino/scripts.pory"
	lockall
# 167 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 168 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 2
# 169 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots3::
# 173 "data/maps/JuranCasino/scripts.pory"
	lockall
# 174 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 175 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 3
# 176 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots4::
# 180 "data/maps/JuranCasino/scripts.pory"
	lockall
# 181 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 182 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 4
# 183 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots5::
# 187 "data/maps/JuranCasino/scripts.pory"
	lockall
# 188 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 189 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 5
# 190 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots6::
# 194 "data/maps/JuranCasino/scripts.pory"
	lockall
# 195 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 196 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 6
# 197 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots7::
# 201 "data/maps/JuranCasino/scripts.pory"
	lockall
# 202 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 203 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 7
# 204 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots8::
# 208 "data/maps/JuranCasino/scripts.pory"
	lockall
# 209 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 210 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 8
# 211 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots9::
# 215 "data/maps/JuranCasino/scripts.pory"
	lockall
# 216 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 217 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 9
# 218 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots10::
# 222 "data/maps/JuranCasino/scripts.pory"
	lockall
# 223 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 224 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 10
# 225 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Slots11::
# 229 "data/maps/JuranCasino/scripts.pory"
	lockall
# 230 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 231 "data/maps/JuranCasino/scripts.pory"
	setvar VAR_0x8009, 11
# 232 "data/maps/JuranCasino/scripts.pory"
	goto JuranCasino_EventScript_PlaySlots
	return


JuranCasino_EventScript_Roulette::
# 236 "data/maps/JuranCasino/scripts.pory"
	lockall
# 237 "data/maps/JuranCasino/scripts.pory"
	call JuranCasino_EventScript_CheckGame
# 238 "data/maps/JuranCasino/scripts.pory"
	releaseall
# 239 "data/maps/JuranCasino/scripts.pory"
	goto Roulette_EventScript_Table1
	return


JuranCasino_EventScript_Poker::
# 243 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_Poker_Text_0, MSGBOX_SIGN
	return


JuranCasino_EventScript_FrontDoors::
# 247 "data/maps/JuranCasino/scripts.pory"
	callnative JuranCasino_GetState
# 248 "data/maps/JuranCasino/scripts.pory"
	compare VAR_RESULT, JURAN_CASINO_REOPENED
	goto_if_lt JuranCasino_EventScript_FrontDoors_2
JuranCasino_EventScript_FrontDoors_1:
	end

JuranCasino_EventScript_FrontDoors_2:
# 249 "data/maps/JuranCasino/scripts.pory"
	msgbox JuranCasino_EventScript_FrontDoors_Text_0, MSGBOX_SIGN
	goto JuranCasino_EventScript_FrontDoors_1


JuranCasino_EventScript_Grunt_Text_0:
# 41 "data/maps/JuranCasino/scripts.pory"
	.string "Team Torrent? There isn't one. I stayed\n"
	.string "for the pay.$"

JuranCasino_EventScript_Grunt_Text_1:
# 43 "data/maps/JuranCasino/scripts.pory"
	.string "You should have seen us at the market,\n"
	.string "in those aprons! I'm never selling\l"
	.string "another cabbage.$"

JuranCasino_EventScript_Suit_Text_0:
# 52 "data/maps/JuranCasino/scripts.pory"
	.string "Behind the curtain? More machines. One\n"
	.string "of them's a bit special. You didn't hear\l"
	.string "that from me.$"

JuranCasino_EventScript_WinnerSlots_Text_0:
# 61 "data/maps/JuranCasino/scripts.pory"
	.string "Seven, seven, seven. I'd stop, but I'm\n"
	.string "paid by the hour.$"

JuranCasino_EventScript_WinnerBank_Text_0:
# 65 "data/maps/JuranCasino/scripts.pory"
	.string "I win here every night! So does he. So\n"
	.string "does he, over there. What are the\l"
	.string "chances?$"

JuranCasino_EventScript_WinnerDice_Text_0:
# 69 "data/maps/JuranCasino/scripts.pory"
	.string "Big. It's always Big. They told me it\n"
	.string "would be.$"

JuranCasino_EventScript_WinnerPoker_Text_0:
# 73 "data/maps/JuranCasino/scripts.pory"
	.string "Everyone at this table works here. It\n"
	.string "does take the fun out of bluffing.$"

JuranCasino_EventScript_WinnerCards_Text_0:
# 77 "data/maps/JuranCasino/scripts.pory"
	.string "When the visitors come, I win, and then\n"
	.string "they all want a go. That's the whole job.$"

JuranCasino_EventScript_Barman_Text_0:
# 81 "data/maps/JuranCasino/scripts.pory"
	.string "I only pour the drinks. I've never seen\n"
	.string "you, and you've never seen me.$"

JuranCasino_EventScript_Cashier_Text_0:
# 85 "data/maps/JuranCasino/scripts.pory"
	.string "We're shut. Until we open, the money\n"
	.string "only goes the one way. Through the\l"
	.string "curtain, and into the back.$"

JuranCasino_EventScript_HonestBarman_Text_0:
# 91 "data/maps/JuranCasino/scripts.pory"
	.string "New owners, new glasses, same barman.\n"
	.string "What can I get you? Soda Pop, I think.\l"
	.string "You look about ten.$"

JuranCasino_EventScript_PokerGuest_Text_0:
# 95 "data/maps/JuranCasino/scripts.pory"
	.string "Four strangers and a fair pack of\n"
	.string "cards. I've lost three hands in a row,\l"
	.string "and I've never been happier!$"

JuranCasino_EventScript_SlotsGuest_Text_0:
# 99 "data/maps/JuranCasino/scripts.pory"
	.string "This one paid out, and then it didn't.\n"
	.string "That's how you know it's honest.$"

JuranCasino_EventScript_KitchenBuyer_Text_0:
# 109 "data/maps/JuranCasino/scripts.pory"
	.string "I run the hotel's kitchen. Everything on\n"
	.string "the menu comes from Pinestamp now, and\l"
	.string "I pay a quarter over the market.\p"
	.string "I take six things in all from one market\n"
	.string "to the next, anything you can eat. Come\l"
	.string "back when you've something for me!$"

JuranCasino_EventScript_KitchenBuyer_Text_1:
# 113 "data/maps/JuranCasino/scripts.pory"
	.string "Pinestamp's grower! The kitchen's\n"
	.string "waiting. Anything you can eat, a quarter\l"
	.string "over the market. What have you\l"
	.string "brought?$"

JuranCasino_EventScript_KitchenBuyer_Text_2:
# 116 "data/maps/JuranCasino/scripts.pory"
	.string "It'll be on somebody's plate tonight.$"

JuranCasino_EventScript_CheckGame_Text_0:
# 127 "data/maps/JuranCasino/scripts.pory"
	.string "It's switched off. There's a police\n"
	.string "notice stuck to it.$"

JuranCasino_EventScript_CheckGame_Text_1:
# 129 "data/maps/JuranCasino/scripts.pory"
	.string "You'd only lose. Everybody here who\n"
	.string "isn't on the payroll does.$"

JuranCasino_EventScript_CheckGame_Text_2:
# 136 "data/maps/JuranCasino/scripts.pory"
	.string "You can't play without a Coin Case.$"

JuranCasino_EventScript_Poker_Text_0:
# 243 "data/maps/JuranCasino/scripts.pory"
	.string "It's a private game.$"

JuranCasino_EventScript_FrontDoors_Text_0:
# 249 "data/maps/JuranCasino/scripts.pory"
	.string "The front doors are bolted from the\n"
	.string "inside. “Opening soon”, says the sign.\l"
	.string "It's been saying it for years.$"

JuranCasino_Text_GruntIntro::
# 47 "data/maps/JuranCasino/scripts.pory"
	.string "Where did you get that key card? We're\n"
	.string "not open. Not to you!$"

JuranCasino_Text_GruntDefeat::
# 48 "data/maps/JuranCasino/scripts.pory"
	.string "That wasn't in the job description.$"

JuranCasino_Text_SuitIntro::
# 55 "data/maps/JuranCasino/scripts.pory"
	.string "Members only past the curtain. And\n"
	.string "we've stopped taking members.$"

JuranCasino_Text_SuitDefeat::
# 56 "data/maps/JuranCasino/scripts.pory"
	.string "I'll have to put that on expenses.$"
