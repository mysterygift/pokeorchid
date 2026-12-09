BattleMarket_EventScript_Guide::
# 8 "data/scripts/battle_market.pory"
	lock
# 9 "data/scripts/battle_market.pory"
	faceplayer
# 10 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Guide_Text_0
# 11 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Guide_Text_1
# 12 "data/scripts/battle_market.pory"
	getpartysize
# 13 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 2
	goto_if_lt BattleMarket_EventScript_Guide_2
# 18 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_Guide_Text_3
# 19 "data/scripts/battle_market.pory"
	waitmessage
# 20 "data/scripts/battle_market.pory"
	multichoice 17, 6, MULTI_LEVEL_MODE, FALSE
# 21 "data/scripts/battle_market.pory"
	switch VAR_RESULT
# 22 "data/scripts/battle_market.pory"
	case FRONTIER_LVL_TENT, BattleMarket_EventScript_Guide_6
# 23 "data/scripts/battle_market.pory"
	case MULTI_B_PRESSED, BattleMarket_EventScript_Guide_6
# 28 "data/scripts/battle_market.pory"
	frontier_set FRONTIER_DATA_LVL_MODE, VAR_RESULT
# 29 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Guide_Text_5
# 30 "data/scripts/battle_market.pory"
	closemessage
# 31 "data/scripts/battle_market.pory"
	callnative RemoveFollowingPokemon
# 32 "data/scripts/battle_market.pory"
	special SavePlayerParty
# 33 "data/scripts/battle_market.pory"
	callnative OrchidMarket_StartRun
# 34 "data/scripts/battle_market.pory"
	warp MAP_BATTLE_MARKET_FLOOR, 9, 14
# 35 "data/scripts/battle_market.pory"
	waitstate
# 36 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_Guide_2:
# 14 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Guide_Text_2
# 15 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_Guide_6:
# 24 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Guide_Text_4
# 25 "data/scripts/battle_market.pory"
	release
	end


BattleMarket_EventScript_FloorOnTransition::
# 43 "data/scripts/battle_market.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 44 "data/scripts/battle_market.pory"
	setflag FLAG_TEMP_2
	return


BattleMarket_EventScript_Arrive::
# 49 "data/scripts/battle_market.pory"
	lockall
# 50 "data/scripts/battle_market.pory"
	setvar VAR_TEMP_0, 1
# 51 "data/scripts/battle_market.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
# 52 "data/scripts/battle_market.pory"
	waitmovement 0
# 53 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferOrder
# 54 "data/scripts/battle_market.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleMarket_EventScript_Arrive_2
BattleMarket_EventScript_Arrive_1:
# 57 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Arrive_Text_1
# 58 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Arrive_Text_2
# 59 "data/scripts/battle_market.pory"
	releaseall
	end

BattleMarket_EventScript_Arrive_2:
# 55 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Arrive_Text_0
	goto BattleMarket_EventScript_Arrive_1


BattleMarket_EventScript_Stall0::
# 63 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 0
# 63 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall1::
# 64 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 1
# 64 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall2::
# 65 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 2
# 65 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall3::
# 66 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 3
# 66 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall4::
# 67 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 4
# 67 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall5::
# 68 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 5
# 68 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall6::
# 69 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 6
# 69 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall7::
# 70 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 7
# 70 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall::
# 73 "data/scripts/battle_market.pory"
	lock
# 74 "data/scripts/battle_market.pory"
	faceplayer
# 75 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferStall
# 76 "data/scripts/battle_market.pory"
	switch VAR_RESULT
# 77 "data/scripts/battle_market.pory"
	case 1, BattleMarket_EventScript_Stall_3
# 81 "data/scripts/battle_market.pory"
	case 2, BattleMarket_EventScript_Stall_4
# 85 "data/scripts/battle_market.pory"
	case 3, BattleMarket_EventScript_Stall_5
# 90 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Stall_Text_3, MSGBOX_YESNO
# 91 "data/scripts/battle_market.pory"
	compare VAR_RESULT, YES
	goto_if_ne BattleMarket_EventScript_Stall_7
# 96 "data/scripts/battle_market.pory"
	callnative OrchidMarket_PrepareStallBattle
# 97 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Stall_Text_5
# 98 "data/scripts/battle_market.pory"
	closemessage
# 99 "data/scripts/battle_market.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 100 "data/scripts/battle_market.pory"
	waitstate
# 101 "data/scripts/battle_market.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 102 "data/scripts/battle_market.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleMarket_EventScript_Stall_10
BattleMarket_EventScript_Stall_9:
# 105 "data/scripts/battle_market.pory"
	callnative OrchidMarket_WinBattle
# 106 "data/scripts/battle_market.pory"
	copyvar VAR_TEMP_1, VAR_RESULT
# 107 "data/scripts/battle_market.pory"
	playfanfare MUS_OBTAIN_ITEM
# 108 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_Stall_Text_6
# 109 "data/scripts/battle_market.pory"
	waitmessage
# 110 "data/scripts/battle_market.pory"
	waitfanfare
# 111 "data/scripts/battle_market.pory"
	compare VAR_TEMP_1, 1
	goto_if_eq BattleMarket_EventScript_Stall_13
BattleMarket_EventScript_Stall_12:
# 114 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_AfterStall
	return

BattleMarket_EventScript_Stall_3:
# 78 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Stall_Text_0
# 79 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_Stall_4:
# 82 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Stall_Text_1
# 83 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_Stall_5:
# 86 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Stall_Text_2
# 87 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_Stall_7:
# 92 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Stall_Text_4
# 93 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_Stall_10:
# 103 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Lost
	goto BattleMarket_EventScript_Stall_9

BattleMarket_EventScript_Stall_13:
# 112 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_BasketFull
	goto BattleMarket_EventScript_Stall_12


BattleMarket_EventScript_AfterStall::
# 118 "data/scripts/battle_market.pory"
	callnative OrchidMarket_GetProgress
# 119 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 0
	goto_if_eq BattleMarket_EventScript_AfterStall_2
# 122 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_AfterStall_Text_1
BattleMarket_EventScript_AfterStall_1:
# 124 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_AfterStall_2:
# 120 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_AfterStall_Text_0
	goto BattleMarket_EventScript_AfterStall_1


BattleMarket_EventScript_BasketFull::
# 129 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferPending
# 130 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_BasketFull_Text_0
# 131 "data/scripts/battle_market.pory"
	waitmessage
# 132 "data/scripts/battle_market.pory"
	call BattleMarket_EventScript_PushBasket
# 133 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_BasketFull_Text_1, 6
# 134 "data/scripts/battle_market.pory"
	dynmultistack 0, 0, TRUE, 7, FALSE, 0, NULL
# 135 "data/scripts/battle_market.pory"
	callnative OrchidMarket_SwapPending
# 136 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_AfterStall
	return


BattleMarket_EventScript_PushBasket::
# 141 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 0
# 142 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferBasketSlot
# 143 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 0
	goto_if_ne BattleMarket_EventScript_PushBasket_2
BattleMarket_EventScript_PushBasket_1:
# 144 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 1
# 145 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferBasketSlot
# 146 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 0
	goto_if_ne BattleMarket_EventScript_PushBasket_5
BattleMarket_EventScript_PushBasket_4:
# 147 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 2
# 148 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferBasketSlot
# 149 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 0
	goto_if_ne BattleMarket_EventScript_PushBasket_8
BattleMarket_EventScript_PushBasket_7:
# 150 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 3
# 151 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferBasketSlot
# 152 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 0
	goto_if_ne BattleMarket_EventScript_PushBasket_11
BattleMarket_EventScript_PushBasket_10:
# 153 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 4
# 154 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferBasketSlot
# 155 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 0
	goto_if_ne BattleMarket_EventScript_PushBasket_14
BattleMarket_EventScript_PushBasket_13:
# 156 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 5
# 157 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferBasketSlot
# 158 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 0
	goto_if_ne BattleMarket_EventScript_PushBasket_17
BattleMarket_EventScript_PushBasket_16:
	return

BattleMarket_EventScript_PushBasket_2:
# 143 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_PushBasket_Text_0, 0
	goto BattleMarket_EventScript_PushBasket_1

BattleMarket_EventScript_PushBasket_5:
# 146 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_PushBasket_Text_0, 1
	goto BattleMarket_EventScript_PushBasket_4

BattleMarket_EventScript_PushBasket_8:
# 149 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_PushBasket_Text_0, 2
	goto BattleMarket_EventScript_PushBasket_7

BattleMarket_EventScript_PushBasket_11:
# 152 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_PushBasket_Text_0, 3
	goto BattleMarket_EventScript_PushBasket_10

BattleMarket_EventScript_PushBasket_14:
# 155 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_PushBasket_Text_0, 4
	goto BattleMarket_EventScript_PushBasket_13

BattleMarket_EventScript_PushBasket_17:
# 158 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_PushBasket_Text_0, 5
	goto BattleMarket_EventScript_PushBasket_16


BattleMarket_EventScript_Chef::
# 165 "data/scripts/battle_market.pory"
	lock
# 166 "data/scripts/battle_market.pory"
	faceplayer
# 167 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_ChefMenu
	return


BattleMarket_EventScript_ChefMenu::
# 171 "data/scripts/battle_market.pory"
	callnative OrchidMarket_GetProgress
# 172 "data/scripts/battle_market.pory"
	copyvar VAR_TEMP_1, VAR_RESULT
# 173 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_ChefMenu_Text_0
# 174 "data/scripts/battle_market.pory"
	waitmessage
# 175 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_ChefMenu_Text_1, 0
# 176 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_ChefMenu_Text_2, 1
# 177 "data/scripts/battle_market.pory"
	compare VAR_TEMP_1, 0
	goto_if_eq BattleMarket_EventScript_ChefMenu_2
BattleMarket_EventScript_ChefMenu_1:
# 180 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_ChefMenu_Text_4, 3
# 181 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_ChefMenu_Text_5, 4
# 182 "data/scripts/battle_market.pory"
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, NULL
# 183 "data/scripts/battle_market.pory"
	switch VAR_RESULT
# 184 "data/scripts/battle_market.pory"
	case 0, BattleMarket_EventScript_ChefMenu_6
# 188 "data/scripts/battle_market.pory"
	case 1, BattleMarket_EventScript_ChefMenu_7
# 190 "data/scripts/battle_market.pory"
	case 2, BattleMarket_EventScript_ChefMenu_8
# 192 "data/scripts/battle_market.pory"
	case 3, BattleMarket_EventScript_ChefMenu_9
BattleMarket_EventScript_ChefMenu_4:
# 199 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_ChefMenu_Text_8
# 200 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_ChefMenu_2:
# 178 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_ChefMenu_Text_3, 2
	goto BattleMarket_EventScript_ChefMenu_1

BattleMarket_EventScript_ChefMenu_6:
# 185 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferOrder
# 186 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_ChefMenu_Text_6
# 187 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_ChefMenu
	goto BattleMarket_EventScript_ChefMenu_4

BattleMarket_EventScript_ChefMenu_7:
# 189 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Snack
	goto BattleMarket_EventScript_ChefMenu_4

BattleMarket_EventScript_ChefMenu_8:
# 191 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Cook
	goto BattleMarket_EventScript_ChefMenu_4

BattleMarket_EventScript_ChefMenu_9:
# 193 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_ChefMenu_Text_7, MSGBOX_YESNO
# 194 "data/scripts/battle_market.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleMarket_EventScript_ChefMenu_11
BattleMarket_EventScript_ChefMenu_10:
# 197 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_ChefMenu
	goto BattleMarket_EventScript_ChefMenu_4

BattleMarket_EventScript_ChefMenu_11:
# 195 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Leave
	goto BattleMarket_EventScript_ChefMenu_10


BattleMarket_EventScript_Snack::
# 205 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_Snack_Text_0
# 206 "data/scripts/battle_market.pory"
	waitmessage
# 207 "data/scripts/battle_market.pory"
	call BattleMarket_EventScript_PushBasket
# 208 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_Snack_Text_1, 6
# 209 "data/scripts/battle_market.pory"
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, NULL
# 210 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 6
	goto_if_ge BattleMarket_EventScript_Snack_2
BattleMarket_EventScript_Snack_1:
# 213 "data/scripts/battle_market.pory"
	callnative OrchidMarket_Snack
# 214 "data/scripts/battle_market.pory"
	playse SE_USE_ITEM
# 215 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Snack_Text_2
# 216 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_ChefMenu
	return

BattleMarket_EventScript_Snack_2:
# 211 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_ChefMenu
	goto BattleMarket_EventScript_Snack_1


BattleMarket_EventScript_Cook::
# 220 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_Cook_Text_0
# 221 "data/scripts/battle_market.pory"
	waitmessage
# 222 "data/scripts/battle_market.pory"
	setvar VAR_0x8006, 0
# 223 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_CookMenu
	return


BattleMarket_EventScript_CookMenu::
# 228 "data/scripts/battle_market.pory"
	call BattleMarket_EventScript_PushBasket
# 229 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_CookMenu_Text_0, 6
# 230 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_CookMenu_Text_1, 7
# 231 "data/scripts/battle_market.pory"
	dynmultistack 0, 0, FALSE, 8, FALSE, VAR_0x8006, NULL
# 232 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 7
	goto_if_eq BattleMarket_EventScript_CookMenu_2
# 232 "data/scripts/battle_market.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq BattleMarket_EventScript_CookMenu_2
BattleMarket_EventScript_CookMenu_1:
# 235 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 6
	goto_if_eq BattleMarket_EventScript_CookMenu_7
BattleMarket_EventScript_CookMenu_6:
# 238 "data/scripts/battle_market.pory"
	callnative OrchidMarket_PotToggle
# 239 "data/scripts/battle_market.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq BattleMarket_EventScript_CookMenu_10
BattleMarket_EventScript_CookMenu_9:
# 243 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_CookMenu
	return

BattleMarket_EventScript_CookMenu_2:
# 233 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_ChefMenu
	goto BattleMarket_EventScript_CookMenu_1

BattleMarket_EventScript_CookMenu_7:
# 236 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_CookIt
	goto BattleMarket_EventScript_CookMenu_6

BattleMarket_EventScript_CookMenu_10:
# 240 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_CookMenu_Text_2
# 241 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Cook
	goto BattleMarket_EventScript_CookMenu_9


BattleMarket_EventScript_CookIt::
# 247 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_CookIt_Text_0, MSGBOX_YESNO
# 248 "data/scripts/battle_market.pory"
	compare VAR_RESULT, YES
	goto_if_ne BattleMarket_EventScript_CookIt_2
BattleMarket_EventScript_CookIt_1:
# 251 "data/scripts/battle_market.pory"
	closemessage
# 252 "data/scripts/battle_market.pory"
	playse SE_M_FLAME_WHEEL
# 253 "data/scripts/battle_market.pory"
	waitse
# 254 "data/scripts/battle_market.pory"
	callnative OrchidMarket_Cook
# 255 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 1
	goto_if_eq BattleMarket_EventScript_CookIt_5
# 258 "data/scripts/battle_market.pory"
	playfanfare MUS_LEVEL_UP
# 259 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_CookIt_Text_2
# 260 "data/scripts/battle_market.pory"
	waitmessage
# 261 "data/scripts/battle_market.pory"
	waitfanfare
BattleMarket_EventScript_CookIt_4:
# 263 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Serve
	return

BattleMarket_EventScript_CookIt_2:
# 249 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Cook
	goto BattleMarket_EventScript_CookIt_1

BattleMarket_EventScript_CookIt_5:
# 256 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_CookIt_Text_1
	goto BattleMarket_EventScript_CookIt_4


BattleMarket_EventScript_Serve::
# 269 "data/scripts/battle_market.pory"
	callnative OrchidMarket_PrepareServing
# 270 "data/scripts/battle_market.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleMarket_EventScript_Serve_2
# 273 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Serve_Text_1
BattleMarket_EventScript_Serve_1:
# 275 "data/scripts/battle_market.pory"
	closemessage
# 276 "data/scripts/battle_market.pory"
	clearflag FLAG_TEMP_2
# 277 "data/scripts/battle_market.pory"
	addobject LOCALID_MARKET_DINER
# 278 "data/scripts/battle_market.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
# 279 "data/scripts/battle_market.pory"
	waitmovement 0
# 280 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Serve_Text_2
# 281 "data/scripts/battle_market.pory"
	closemessage
# 282 "data/scripts/battle_market.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 283 "data/scripts/battle_market.pory"
	waitstate
# 284 "data/scripts/battle_market.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 285 "data/scripts/battle_market.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleMarket_EventScript_Serve_6
BattleMarket_EventScript_Serve_5:
# 288 "data/scripts/battle_market.pory"
	callnative OrchidMarket_WinBattle
# 289 "data/scripts/battle_market.pory"
	copyvar VAR_TEMP_1, VAR_RESULT
# 290 "data/scripts/battle_market.pory"
	removeobject LOCALID_MARKET_DINER
# 291 "data/scripts/battle_market.pory"
	setflag FLAG_TEMP_2
# 292 "data/scripts/battle_market.pory"
	compare VAR_TEMP_1, 4
	goto_if_eq BattleMarket_EventScript_Serve_9
BattleMarket_EventScript_Serve_8:
# 300 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_SetOver
	return

BattleMarket_EventScript_Serve_2:
# 271 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Serve_Text_0
	goto BattleMarket_EventScript_Serve_1

BattleMarket_EventScript_Serve_6:
# 286 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Lost
	goto BattleMarket_EventScript_Serve_5

BattleMarket_EventScript_Serve_9:
# 293 "data/scripts/battle_market.pory"
	callnative OrchidFacility_BufferStamp
# 294 "data/scripts/battle_market.pory"
	frontier_givesymbol
# 295 "data/scripts/battle_market.pory"
	playfanfare MUS_OBTAIN_SYMBOL
# 296 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_Serve_Text_3
# 297 "data/scripts/battle_market.pory"
	waitmessage
# 298 "data/scripts/battle_market.pory"
	waitfanfare
	goto BattleMarket_EventScript_Serve_8


BattleMarket_EventScript_SetOver::
# 304 "data/scripts/battle_market.pory"
	callnative OrchidMarket_GetProgress
# 305 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_SetOver_Text_0, MSGBOX_YESNO
# 306 "data/scripts/battle_market.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleMarket_EventScript_SetOver_2
# 313 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Leave
	return

BattleMarket_EventScript_SetOver_2:
# 307 "data/scripts/battle_market.pory"
	callnative OrchidMarket_StartSet
# 308 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_SetOver_Text_1
# 309 "data/scripts/battle_market.pory"
	setvar VAR_TEMP_0, 0
# 310 "data/scripts/battle_market.pory"
	release
	end


BattleMarket_EventScript_Lost::
# 317 "data/scripts/battle_market.pory"
	callnative OrchidMarket_GetProgress
# 318 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Lost_Text_0
# 319 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Leave
	return


BattleMarket_EventScript_Leave::
# 323 "data/scripts/battle_market.pory"
	closemessage
# 324 "data/scripts/battle_market.pory"
	callnative OrchidMarket_EndRun
# 325 "data/scripts/battle_market.pory"
	special LoadPlayerParty
# 326 "data/scripts/battle_market.pory"
	special HealPlayerParty
# 327 "data/scripts/battle_market.pory"
	warp MAP_BATTLE_FRONTIER_BATTLE_PALACE_LOBBY, 19, 8
# 328 "data/scripts/battle_market.pory"
	waitstate
# 329 "data/scripts/battle_market.pory"
	release
	end


BattleMarket_EventScript_Guide_Text_0:
# 10 "data/scripts/battle_market.pory"
	.string "Welcome to the Battle Market! Battle\n"
	.string "the stall-holders for ingredients, cook\l"
	.string "the curry on the order ticket and serve\l"
	.string "it to a very hungry diner.$"

BattleMarket_EventScript_Guide_Text_1:
# 11 "data/scripts/battle_market.pory"
	.string "You'll use your own Pokémon, all of them,\n"
	.string "in Double Battles. Your team only heals\l"
	.string "at the start of each service, so pace\l"
	.string "yourself!$"

BattleMarket_EventScript_Guide_Text_2:
# 14 "data/scripts/battle_market.pory"
	.string "Double Battles need at least two\n"
	.string "Pokémon. Come back with a bigger team!$"

BattleMarket_EventScript_Guide_Text_3:
# 18 "data/scripts/battle_market.pory"
	.string "Which level would you like to cook at?$"

BattleMarket_EventScript_Guide_Text_4:
# 24 "data/scripts/battle_market.pory"
	.string "The stalls are open whenever you're\n"
	.string "hungry.$"

BattleMarket_EventScript_Guide_Text_5:
# 29 "data/scripts/battle_market.pory"
	.string "Grab an apron and head on in!$"

BattleMarket_EventScript_Arrive_Text_0:
# 55 "data/scripts/battle_market.pory"
	.string "Chef: Today the Head Chef is dining\n"
	.string "with us. Don't let me down!$"

BattleMarket_EventScript_Arrive_Text_1:
# 57 "data/scripts/battle_market.pory"
	.string "Chef: Here's the order. {STR_VAR_1},\n"
	.string "{STR_VAR_2}, heat {STR_VAR_3}!$"

BattleMarket_EventScript_Arrive_Text_2:
# 58 "data/scripts/battle_market.pory"
	.string "Chef: Battle six of the eight stalls for\n"
	.string "ingredients, then come back to me to\l"
	.string "cook.$"

BattleMarket_EventScript_Stall_Text_0:
# 78 "data/scripts/battle_market.pory"
	.string "Thanks for your custom! Good luck with\n"
	.string "the cooking.$"

BattleMarket_EventScript_Stall_Text_1:
# 82 "data/scripts/battle_market.pory"
	.string "Sorry, rush hour cleaned me out!\n"
	.string "Nothing left today.$"

BattleMarket_EventScript_Stall_Text_2:
# 86 "data/scripts/battle_market.pory"
	.string "Your basket's done for this service. Go\n"
	.string "and cook!$"

BattleMarket_EventScript_Stall_Text_3:
# 90 "data/scripts/battle_market.pory"
	.string "Welcome to the {STR_VAR_3}! Today\n"
	.string "it's {STR_VAR_1}. It's a\l"
	.string "{STR_VAR_2} stall. Battle me for it?$"

BattleMarket_EventScript_Stall_Text_4:
# 92 "data/scripts/battle_market.pory"
	.string "Come back when you're hungry!$"

BattleMarket_EventScript_Stall_Text_5:
# 97 "data/scripts/battle_market.pory"
	.string "Then show me what you've got!$"

BattleMarket_EventScript_Stall_Text_6:
# 108 "data/scripts/battle_market.pory"
	.string "{PLAYER} got {STR_VAR_1}!$"

BattleMarket_EventScript_AfterStall_Text_0:
# 120 "data/scripts/battle_market.pory"
	.string "That's your six stalls! Take your\n"
	.string "basket to the Chef and start cooking.$"

BattleMarket_EventScript_AfterStall_Text_1:
# 122 "data/scripts/battle_market.pory"
	.string "Stalls left to battle this service:\n"
	.string "{STR_VAR_2}.$"

BattleMarket_EventScript_BasketFull_Text_0:
# 130 "data/scripts/battle_market.pory"
	.string "Your basket is full! Drop something to\n"
	.string "make room for the {STR_VAR_1}?$"

BattleMarket_EventScript_BasketFull_Text_1:
# 133 "data/scripts/battle_market.pory"
	.string "Keep my basket$"

BattleMarket_EventScript_PushBasket_Text_0:
# 143 "data/scripts/battle_market.pory"
	.string "{STR_VAR_1}$"

BattleMarket_EventScript_ChefMenu_Text_0:
# 173 "data/scripts/battle_market.pory"
	.string "Chef: What do you need?$"

BattleMarket_EventScript_ChefMenu_Text_1:
# 175 "data/scripts/battle_market.pory"
	.string "Order ticket$"

BattleMarket_EventScript_ChefMenu_Text_2:
# 176 "data/scripts/battle_market.pory"
	.string "Snack$"

BattleMarket_EventScript_ChefMenu_Text_3:
# 178 "data/scripts/battle_market.pory"
	.string "Cook!$"

BattleMarket_EventScript_ChefMenu_Text_4:
# 180 "data/scripts/battle_market.pory"
	.string "Quit the Market$"

BattleMarket_EventScript_ChefMenu_Text_5:
# 181 "data/scripts/battle_market.pory"
	.string "Nothing$"

BattleMarket_EventScript_ChefMenu_Text_6:
# 186 "data/scripts/battle_market.pory"
	.string "Chef: The order is {STR_VAR_1},\n"
	.string "{STR_VAR_2}, heat {STR_VAR_3}.$"

BattleMarket_EventScript_ChefMenu_Text_7:
# 193 "data/scripts/battle_market.pory"
	.string "Chef: Hang up your apron and leave the\n"
	.string "Market?$"

BattleMarket_EventScript_ChefMenu_Text_8:
# 199 "data/scripts/battle_market.pory"
	.string "Chef: Off you go, then!$"

BattleMarket_EventScript_Snack_Text_0:
# 205 "data/scripts/battle_market.pory"
	.string "Chef: Eat an ingredient for a boost in\n"
	.string "your next battle? It won't go in the\l"
	.string "curry, mind.$"

BattleMarket_EventScript_Snack_Text_1:
# 208 "data/scripts/battle_market.pory"
	.string "Cancel$"

BattleMarket_EventScript_Snack_Text_2:
# 215 "data/scripts/battle_market.pory"
	.string "{PLAYER}'s team shared the\n"
	.string "{STR_VAR_1}! Their {STR_VAR_2}\l"
	.string "will rise in the next battle.$"

BattleMarket_EventScript_Cook_Text_0:
# 220 "data/scripts/battle_market.pory"
	.string "Chef: Pick up to five ingredients for\n"
	.string "the pot.$"

BattleMarket_EventScript_CookMenu_Text_0:
# 229 "data/scripts/battle_market.pory"
	.string "Cook it!$"

BattleMarket_EventScript_CookMenu_Text_1:
# 230 "data/scripts/battle_market.pory"
	.string "Not yet$"

BattleMarket_EventScript_CookMenu_Text_2:
# 240 "data/scripts/battle_market.pory"
	.string "Chef: The pot's full! Five ingredients\n"
	.string "at most.$"

BattleMarket_EventScript_CookIt_Text_0:
# 247 "data/scripts/battle_market.pory"
	.string "Chef: Into the pot it goes. Ready?$"

BattleMarket_EventScript_CookIt_Text_1:
# 256 "data/scripts/battle_market.pory"
	.string "Chef: No base, or no main... That isn't\n"
	.string "the order at all!$"

BattleMarket_EventScript_CookIt_Text_2:
# 259 "data/scripts/battle_market.pory"
	.string "Chef: The dish scores {STR_VAR_2}.\n"
	.string "Grade {STR_VAR_1}!$"

BattleMarket_EventScript_Serve_Text_0:
# 271 "data/scripts/battle_market.pory"
	.string "The Head Chef takes a seat. Time to\n"
	.string "serve!$"

BattleMarket_EventScript_Serve_Text_1:
# 273 "data/scripts/battle_market.pory"
	.string "A Food Critic takes a seat. Time to\n"
	.string "serve!$"

BattleMarket_EventScript_Serve_Text_2:
# 280 "data/scripts/battle_market.pory"
	.string "Diner: Let's see if this curry is worth\n"
	.string "the wait!$"

BattleMarket_EventScript_Serve_Text_3:
# 296 "data/scripts/battle_market.pory"
	.string "{PLAYER}'s Pokétopia Pass got the\n"
	.string "{STR_VAR_1}!$"

BattleMarket_EventScript_SetOver_Text_0:
# 305 "data/scripts/battle_market.pory"
	.string "Chef: Service complete! Services\n"
	.string "cleared: {STR_VAR_1}. Ready for the\l"
	.string "next one?$"

BattleMarket_EventScript_SetOver_Text_1:
# 308 "data/scripts/battle_market.pory"
	.string "Chef: Your team's had a rest. Here\n"
	.string "comes the next order!$"

BattleMarket_EventScript_Lost_Text_0:
# 318 "data/scripts/battle_market.pory"
	.string "Your team is out of steam... The Market\n"
	.string "run is over. Services cleared:\l"
	.string "{STR_VAR_1}.$"
