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
	msgbox BattleMarket_EventScript_Guide_Text_2
# 13 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Guide_Text_3
# 14 "data/scripts/battle_market.pory"
	getpartysize
# 15 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 2
	goto_if_lt BattleMarket_EventScript_Guide_2
# 20 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_Guide_Text_5
# 21 "data/scripts/battle_market.pory"
	waitmessage
# 22 "data/scripts/battle_market.pory"
	multichoice 17, 6, MULTI_LEVEL_MODE, FALSE
# 23 "data/scripts/battle_market.pory"
	switch VAR_RESULT
# 24 "data/scripts/battle_market.pory"
	case FRONTIER_LVL_TENT, BattleMarket_EventScript_Guide_6
# 25 "data/scripts/battle_market.pory"
	case MULTI_B_PRESSED, BattleMarket_EventScript_Guide_6
# 30 "data/scripts/battle_market.pory"
	frontier_set FRONTIER_DATA_LVL_MODE, VAR_RESULT
# 31 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Guide_Text_7
# 32 "data/scripts/battle_market.pory"
	closemessage
# 33 "data/scripts/battle_market.pory"
	callnative RemoveFollowingPokemon
# 34 "data/scripts/battle_market.pory"
	special SavePlayerParty
# 35 "data/scripts/battle_market.pory"
	callnative OrchidMarket_StartRun
# 36 "data/scripts/battle_market.pory"
	warp MAP_BATTLE_MARKET_FLOOR, 9, 14
# 37 "data/scripts/battle_market.pory"
	waitstate
# 38 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_Guide_2:
# 16 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Guide_Text_4
# 17 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_Guide_6:
# 26 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Guide_Text_6
# 27 "data/scripts/battle_market.pory"
	release
	end


BattleMarket_EventScript_FloorOnTransition::
# 45 "data/scripts/battle_market.pory"
	setflag FLAG_TEMP_HIDE_FOLLOWER
# 46 "data/scripts/battle_market.pory"
	setflag FLAG_TEMP_2
	return


BattleMarket_EventScript_Arrive::
# 51 "data/scripts/battle_market.pory"
	lockall
# 52 "data/scripts/battle_market.pory"
	setvar VAR_TEMP_0, 1
# 53 "data/scripts/battle_market.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceUp
# 54 "data/scripts/battle_market.pory"
	waitmovement 0
# 55 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferOrder
# 56 "data/scripts/battle_market.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleMarket_EventScript_Arrive_2
BattleMarket_EventScript_Arrive_1:
# 59 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Arrive_Text_1
# 60 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Arrive_Text_2
# 61 "data/scripts/battle_market.pory"
	releaseall
	end

BattleMarket_EventScript_Arrive_2:
# 57 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Arrive_Text_0
	goto BattleMarket_EventScript_Arrive_1


BattleMarket_EventScript_Stall0::
# 65 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 0
# 65 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall1::
# 66 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 1
# 66 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall2::
# 67 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 2
# 67 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall3::
# 68 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 3
# 68 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall4::
# 69 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 4
# 69 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall5::
# 70 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 5
# 70 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall6::
# 71 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 6
# 71 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall7::
# 72 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 7
# 72 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Stall
	return


BattleMarket_EventScript_Stall::
# 75 "data/scripts/battle_market.pory"
	lock
# 76 "data/scripts/battle_market.pory"
	faceplayer
# 77 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferStall
# 78 "data/scripts/battle_market.pory"
	switch VAR_RESULT
# 79 "data/scripts/battle_market.pory"
	case 1, BattleMarket_EventScript_Stall_3
# 83 "data/scripts/battle_market.pory"
	case 2, BattleMarket_EventScript_Stall_4
# 87 "data/scripts/battle_market.pory"
	case 3, BattleMarket_EventScript_Stall_5
# 92 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Stall_Text_3, MSGBOX_YESNO
# 93 "data/scripts/battle_market.pory"
	compare VAR_RESULT, YES
	goto_if_ne BattleMarket_EventScript_Stall_7
# 98 "data/scripts/battle_market.pory"
	callnative OrchidMarket_PrepareStallBattle
# 99 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Stall_Text_5
# 100 "data/scripts/battle_market.pory"
	closemessage
# 101 "data/scripts/battle_market.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 102 "data/scripts/battle_market.pory"
	waitstate
# 103 "data/scripts/battle_market.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 104 "data/scripts/battle_market.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleMarket_EventScript_Stall_10
BattleMarket_EventScript_Stall_9:
# 107 "data/scripts/battle_market.pory"
	callnative OrchidMarket_WinBattle
# 108 "data/scripts/battle_market.pory"
	copyvar VAR_TEMP_1, VAR_RESULT
# 109 "data/scripts/battle_market.pory"
	playfanfare MUS_OBTAIN_ITEM
# 110 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_Stall_Text_6
# 111 "data/scripts/battle_market.pory"
	waitmessage
# 112 "data/scripts/battle_market.pory"
	waitfanfare
# 113 "data/scripts/battle_market.pory"
	compare VAR_TEMP_1, 1
	goto_if_eq BattleMarket_EventScript_Stall_13
BattleMarket_EventScript_Stall_12:
# 116 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_AfterStall
	return

BattleMarket_EventScript_Stall_3:
# 80 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Stall_Text_0
# 81 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_Stall_4:
# 84 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Stall_Text_1
# 85 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_Stall_5:
# 88 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Stall_Text_2
# 89 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_Stall_7:
# 94 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Stall_Text_4
# 95 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_Stall_10:
# 105 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Lost
	goto BattleMarket_EventScript_Stall_9

BattleMarket_EventScript_Stall_13:
# 114 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_BasketFull
	goto BattleMarket_EventScript_Stall_12


BattleMarket_EventScript_AfterStall::
# 120 "data/scripts/battle_market.pory"
	callnative OrchidMarket_GetProgress
# 121 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 0
	goto_if_eq BattleMarket_EventScript_AfterStall_2
# 124 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_AfterStall_Text_1
BattleMarket_EventScript_AfterStall_1:
# 126 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_AfterStall_2:
# 122 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_AfterStall_Text_0
	goto BattleMarket_EventScript_AfterStall_1


BattleMarket_EventScript_BasketFull::
# 131 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferPending
# 132 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_BasketFull_Text_0
# 133 "data/scripts/battle_market.pory"
	waitmessage
# 134 "data/scripts/battle_market.pory"
	call BattleMarket_EventScript_PushBasket
# 135 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_BasketFull_Text_1, 6
# 136 "data/scripts/battle_market.pory"
	dynmultistack 0, 0, TRUE, 7, FALSE, 0, NULL
# 137 "data/scripts/battle_market.pory"
	callnative OrchidMarket_SwapPending
# 138 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_AfterStall
	return


BattleMarket_EventScript_PushBasket::
# 143 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 0
# 144 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferBasketSlot
# 145 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 0
	goto_if_ne BattleMarket_EventScript_PushBasket_2
BattleMarket_EventScript_PushBasket_1:
# 146 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 1
# 147 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferBasketSlot
# 148 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 0
	goto_if_ne BattleMarket_EventScript_PushBasket_5
BattleMarket_EventScript_PushBasket_4:
# 149 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 2
# 150 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferBasketSlot
# 151 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 0
	goto_if_ne BattleMarket_EventScript_PushBasket_8
BattleMarket_EventScript_PushBasket_7:
# 152 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 3
# 153 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferBasketSlot
# 154 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 0
	goto_if_ne BattleMarket_EventScript_PushBasket_11
BattleMarket_EventScript_PushBasket_10:
# 155 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 4
# 156 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferBasketSlot
# 157 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 0
	goto_if_ne BattleMarket_EventScript_PushBasket_14
BattleMarket_EventScript_PushBasket_13:
# 158 "data/scripts/battle_market.pory"
	setvar VAR_0x8004, 5
# 159 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferBasketSlot
# 160 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 0
	goto_if_ne BattleMarket_EventScript_PushBasket_17
BattleMarket_EventScript_PushBasket_16:
	return

BattleMarket_EventScript_PushBasket_2:
# 145 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_PushBasket_Text_0, 0
	goto BattleMarket_EventScript_PushBasket_1

BattleMarket_EventScript_PushBasket_5:
# 148 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_PushBasket_Text_0, 1
	goto BattleMarket_EventScript_PushBasket_4

BattleMarket_EventScript_PushBasket_8:
# 151 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_PushBasket_Text_0, 2
	goto BattleMarket_EventScript_PushBasket_7

BattleMarket_EventScript_PushBasket_11:
# 154 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_PushBasket_Text_0, 3
	goto BattleMarket_EventScript_PushBasket_10

BattleMarket_EventScript_PushBasket_14:
# 157 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_PushBasket_Text_0, 4
	goto BattleMarket_EventScript_PushBasket_13

BattleMarket_EventScript_PushBasket_17:
# 160 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_PushBasket_Text_0, 5
	goto BattleMarket_EventScript_PushBasket_16


BattleMarket_EventScript_Chef::
# 167 "data/scripts/battle_market.pory"
	lock
# 168 "data/scripts/battle_market.pory"
	faceplayer
# 169 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_ChefMenu
	return


BattleMarket_EventScript_ChefMenu::
# 173 "data/scripts/battle_market.pory"
	callnative OrchidMarket_GetProgress
# 174 "data/scripts/battle_market.pory"
	copyvar VAR_TEMP_1, VAR_RESULT
# 175 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_ChefMenu_Text_0
# 176 "data/scripts/battle_market.pory"
	waitmessage
# 177 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_ChefMenu_Text_1, 0
# 178 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_ChefMenu_Text_2, 1
# 179 "data/scripts/battle_market.pory"
	compare VAR_TEMP_1, 0
	goto_if_eq BattleMarket_EventScript_ChefMenu_2
BattleMarket_EventScript_ChefMenu_1:
# 182 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_ChefMenu_Text_4, 3
# 183 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_ChefMenu_Text_5, 4
# 184 "data/scripts/battle_market.pory"
	dynmultistack 0, 0, FALSE, 5, FALSE, 0, NULL
# 185 "data/scripts/battle_market.pory"
	switch VAR_RESULT
# 186 "data/scripts/battle_market.pory"
	case 0, BattleMarket_EventScript_ChefMenu_6
# 190 "data/scripts/battle_market.pory"
	case 1, BattleMarket_EventScript_ChefMenu_7
# 192 "data/scripts/battle_market.pory"
	case 2, BattleMarket_EventScript_ChefMenu_8
# 194 "data/scripts/battle_market.pory"
	case 3, BattleMarket_EventScript_ChefMenu_9
BattleMarket_EventScript_ChefMenu_4:
# 201 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_ChefMenu_Text_8
# 202 "data/scripts/battle_market.pory"
	release
	end

BattleMarket_EventScript_ChefMenu_2:
# 180 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_ChefMenu_Text_3, 2
	goto BattleMarket_EventScript_ChefMenu_1

BattleMarket_EventScript_ChefMenu_6:
# 187 "data/scripts/battle_market.pory"
	callnative OrchidMarket_BufferOrder
# 188 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_ChefMenu_Text_6
# 189 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_ChefMenu
	goto BattleMarket_EventScript_ChefMenu_4

BattleMarket_EventScript_ChefMenu_7:
# 191 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Snack
	goto BattleMarket_EventScript_ChefMenu_4

BattleMarket_EventScript_ChefMenu_8:
# 193 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Cook
	goto BattleMarket_EventScript_ChefMenu_4

BattleMarket_EventScript_ChefMenu_9:
# 195 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_ChefMenu_Text_7, MSGBOX_YESNO
# 196 "data/scripts/battle_market.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleMarket_EventScript_ChefMenu_11
BattleMarket_EventScript_ChefMenu_10:
# 199 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_ChefMenu
	goto BattleMarket_EventScript_ChefMenu_4

BattleMarket_EventScript_ChefMenu_11:
# 197 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Leave
	goto BattleMarket_EventScript_ChefMenu_10


BattleMarket_EventScript_Snack::
# 207 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_Snack_Text_0
# 208 "data/scripts/battle_market.pory"
	waitmessage
# 209 "data/scripts/battle_market.pory"
	call BattleMarket_EventScript_PushBasket
# 210 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_Snack_Text_1, 6
# 211 "data/scripts/battle_market.pory"
	dynmultistack 0, 0, FALSE, 7, FALSE, 0, NULL
# 212 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 6
	goto_if_ge BattleMarket_EventScript_Snack_2
BattleMarket_EventScript_Snack_1:
# 215 "data/scripts/battle_market.pory"
	callnative OrchidMarket_Snack
# 216 "data/scripts/battle_market.pory"
	playse SE_USE_ITEM
# 217 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Snack_Text_2
# 218 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_ChefMenu
	return

BattleMarket_EventScript_Snack_2:
# 213 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_ChefMenu
	goto BattleMarket_EventScript_Snack_1


BattleMarket_EventScript_Cook::
# 222 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_Cook_Text_0
# 223 "data/scripts/battle_market.pory"
	waitmessage
# 224 "data/scripts/battle_market.pory"
	setvar VAR_0x8006, 0
# 225 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_CookMenu
	return


BattleMarket_EventScript_CookMenu::
# 230 "data/scripts/battle_market.pory"
	call BattleMarket_EventScript_PushBasket
# 231 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_CookMenu_Text_0, 6
# 232 "data/scripts/battle_market.pory"
	dynmultipush BattleMarket_EventScript_CookMenu_Text_1, 7
# 233 "data/scripts/battle_market.pory"
	dynmultistack 0, 0, FALSE, 8, FALSE, VAR_0x8006, NULL
# 234 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 7
	goto_if_eq BattleMarket_EventScript_CookMenu_2
# 234 "data/scripts/battle_market.pory"
	compare VAR_RESULT, MULTI_B_PRESSED
	goto_if_eq BattleMarket_EventScript_CookMenu_2
BattleMarket_EventScript_CookMenu_1:
# 237 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 6
	goto_if_eq BattleMarket_EventScript_CookMenu_7
BattleMarket_EventScript_CookMenu_6:
# 240 "data/scripts/battle_market.pory"
	callnative OrchidMarket_PotToggle
# 241 "data/scripts/battle_market.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq BattleMarket_EventScript_CookMenu_10
BattleMarket_EventScript_CookMenu_9:
# 245 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_CookMenu
	return

BattleMarket_EventScript_CookMenu_2:
# 235 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_ChefMenu
	goto BattleMarket_EventScript_CookMenu_1

BattleMarket_EventScript_CookMenu_7:
# 238 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_CookIt
	goto BattleMarket_EventScript_CookMenu_6

BattleMarket_EventScript_CookMenu_10:
# 242 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_CookMenu_Text_2
# 243 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Cook
	goto BattleMarket_EventScript_CookMenu_9


BattleMarket_EventScript_CookIt::
# 249 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_CookIt_Text_0, MSGBOX_YESNO
# 250 "data/scripts/battle_market.pory"
	compare VAR_RESULT, YES
	goto_if_ne BattleMarket_EventScript_CookIt_2
BattleMarket_EventScript_CookIt_1:
# 253 "data/scripts/battle_market.pory"
	closemessage
# 254 "data/scripts/battle_market.pory"
	playse SE_M_FLAME_WHEEL
# 255 "data/scripts/battle_market.pory"
	waitse
# 256 "data/scripts/battle_market.pory"
	callnative OrchidMarket_Cook
# 257 "data/scripts/battle_market.pory"
	compare VAR_RESULT, 1
	goto_if_eq BattleMarket_EventScript_CookIt_5
# 260 "data/scripts/battle_market.pory"
	playfanfare MUS_LEVEL_UP
# 261 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_CookIt_Text_2
# 262 "data/scripts/battle_market.pory"
	waitmessage
# 263 "data/scripts/battle_market.pory"
	waitfanfare
BattleMarket_EventScript_CookIt_4:
# 265 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Serve
	return

BattleMarket_EventScript_CookIt_2:
# 251 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Cook
	goto BattleMarket_EventScript_CookIt_1

BattleMarket_EventScript_CookIt_5:
# 258 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_CookIt_Text_1
	goto BattleMarket_EventScript_CookIt_4


BattleMarket_EventScript_Serve::
# 271 "data/scripts/battle_market.pory"
	callnative OrchidMarket_PrepareServing
# 272 "data/scripts/battle_market.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleMarket_EventScript_Serve_2
# 275 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Serve_Text_1
BattleMarket_EventScript_Serve_1:
# 277 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Serve_Text_2
# 278 "data/scripts/battle_market.pory"
	closemessage
# 279 "data/scripts/battle_market.pory"
	clearflag FLAG_TEMP_2
# 280 "data/scripts/battle_market.pory"
	addobject LOCALID_MARKET_DINER
# 281 "data/scripts/battle_market.pory"
	applymovement OBJ_EVENT_ID_PLAYER, Common_Movement_FaceLeft
# 282 "data/scripts/battle_market.pory"
	waitmovement 0
# 283 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Serve_Text_3
# 284 "data/scripts/battle_market.pory"
	closemessage
# 285 "data/scripts/battle_market.pory"
	dofacilitytrainerbattle FACILITY_BATTLE_TOWER
# 286 "data/scripts/battle_market.pory"
	waitstate
# 287 "data/scripts/battle_market.pory"
	frontier_get FRONTIER_DATA_BATTLE_OUTCOME
# 288 "data/scripts/battle_market.pory"
	compare VAR_RESULT, B_OUTCOME_WON
	goto_if_ne BattleMarket_EventScript_Serve_6
BattleMarket_EventScript_Serve_5:
# 291 "data/scripts/battle_market.pory"
	callnative OrchidMarket_WinBattle
# 292 "data/scripts/battle_market.pory"
	copyvar VAR_TEMP_1, VAR_RESULT
# 293 "data/scripts/battle_market.pory"
	removeobject LOCALID_MARKET_DINER
# 294 "data/scripts/battle_market.pory"
	setflag FLAG_TEMP_2
# 295 "data/scripts/battle_market.pory"
	compare VAR_TEMP_1, 4
	goto_if_eq BattleMarket_EventScript_Serve_9
BattleMarket_EventScript_Serve_8:
# 303 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_SetOver
	return

BattleMarket_EventScript_Serve_2:
# 273 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Serve_Text_0
	goto BattleMarket_EventScript_Serve_1

BattleMarket_EventScript_Serve_6:
# 289 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Lost
	goto BattleMarket_EventScript_Serve_5

BattleMarket_EventScript_Serve_9:
# 296 "data/scripts/battle_market.pory"
	callnative OrchidFacility_BufferStamp
# 297 "data/scripts/battle_market.pory"
	frontier_givesymbol
# 298 "data/scripts/battle_market.pory"
	playfanfare MUS_OBTAIN_SYMBOL
# 299 "data/scripts/battle_market.pory"
	message BattleMarket_EventScript_Serve_Text_4
# 300 "data/scripts/battle_market.pory"
	waitmessage
# 301 "data/scripts/battle_market.pory"
	waitfanfare
	goto BattleMarket_EventScript_Serve_8


BattleMarket_EventScript_SetOver::
# 307 "data/scripts/battle_market.pory"
	callnative OrchidMarket_GetProgress
# 308 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_SetOver_Text_0, MSGBOX_YESNO
# 309 "data/scripts/battle_market.pory"
	compare VAR_RESULT, YES
	goto_if_eq BattleMarket_EventScript_SetOver_2
# 316 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Leave
	return

BattleMarket_EventScript_SetOver_2:
# 310 "data/scripts/battle_market.pory"
	callnative OrchidMarket_StartSet
# 311 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_SetOver_Text_1
# 312 "data/scripts/battle_market.pory"
	setvar VAR_TEMP_0, 0
# 313 "data/scripts/battle_market.pory"
	release
	end


BattleMarket_EventScript_Lost::
# 320 "data/scripts/battle_market.pory"
	callnative OrchidMarket_GetProgress
# 321 "data/scripts/battle_market.pory"
	msgbox BattleMarket_EventScript_Lost_Text_0
# 322 "data/scripts/battle_market.pory"
	goto BattleMarket_EventScript_Leave
	return


BattleMarket_EventScript_Leave::
# 326 "data/scripts/battle_market.pory"
	closemessage
# 327 "data/scripts/battle_market.pory"
	callnative OrchidMarket_EndRun
# 328 "data/scripts/battle_market.pory"
	special LoadPlayerParty
# 329 "data/scripts/battle_market.pory"
	special HealPlayerParty
# 330 "data/scripts/battle_market.pory"
	warp MAP_BATTLE_FRONTIER_BATTLE_PALACE_LOBBY, 19, 8
# 331 "data/scripts/battle_market.pory"
	waitstate
# 332 "data/scripts/battle_market.pory"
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
# 12 "data/scripts/battle_market.pory"
	.string "Every turn, the stall's customer calls\n"
	.string "out an order, like something spicy for a\l"
	.string "Fire move. Fill two calls and your\l"
	.string "ingredient gets an extra star!$"

BattleMarket_EventScript_Guide_Text_3:
# 13 "data/scripts/battle_market.pory"
	.string "And mind your Pokémon's tastes. A snack\n"
	.string "in a flavour they love works even\l"
	.string "better, but one they hate just\l"
	.string "confuses them.$"

BattleMarket_EventScript_Guide_Text_4:
# 16 "data/scripts/battle_market.pory"
	.string "Double Battles need at least two\n"
	.string "Pokémon. Come back with a bigger team!$"

BattleMarket_EventScript_Guide_Text_5:
# 20 "data/scripts/battle_market.pory"
	.string "Which level would you like to cook at?$"

BattleMarket_EventScript_Guide_Text_6:
# 26 "data/scripts/battle_market.pory"
	.string "The stalls are open whenever you're\n"
	.string "hungry.$"

BattleMarket_EventScript_Guide_Text_7:
# 31 "data/scripts/battle_market.pory"
	.string "Grab an apron and head on in!$"

BattleMarket_EventScript_Arrive_Text_0:
# 57 "data/scripts/battle_market.pory"
	.string "Chef: Today the Head Chef is dining\n"
	.string "with us. Don't let me down!$"

BattleMarket_EventScript_Arrive_Text_1:
# 59 "data/scripts/battle_market.pory"
	.string "Chef: Here's the order. {STR_VAR_1},\n"
	.string "{STR_VAR_2}, heat {STR_VAR_3}!$"

BattleMarket_EventScript_Arrive_Text_2:
# 60 "data/scripts/battle_market.pory"
	.string "Chef: Battle six of the eight stalls for\n"
	.string "ingredients, then come back to me to\l"
	.string "cook.$"

BattleMarket_EventScript_Stall_Text_0:
# 80 "data/scripts/battle_market.pory"
	.string "Thanks for your custom! Good luck with\n"
	.string "the cooking.$"

BattleMarket_EventScript_Stall_Text_1:
# 84 "data/scripts/battle_market.pory"
	.string "Sorry, rush hour cleaned me out!\n"
	.string "Nothing left today.$"

BattleMarket_EventScript_Stall_Text_2:
# 88 "data/scripts/battle_market.pory"
	.string "Your basket's done for this service. Go\n"
	.string "and cook!$"

BattleMarket_EventScript_Stall_Text_3:
# 92 "data/scripts/battle_market.pory"
	.string "Welcome to the {STR_VAR_3}! Today\n"
	.string "it's {STR_VAR_1}. It's a\l"
	.string "{STR_VAR_2} stall. Battle me for it?$"

BattleMarket_EventScript_Stall_Text_4:
# 94 "data/scripts/battle_market.pory"
	.string "Come back when you're hungry!$"

BattleMarket_EventScript_Stall_Text_5:
# 99 "data/scripts/battle_market.pory"
	.string "Then show me what you've got! My first\n"
	.string "customer wants {STR_VAR_2}.$"

BattleMarket_EventScript_Stall_Text_6:
# 110 "data/scripts/battle_market.pory"
	.string "{PLAYER} got {STR_VAR_1}!$"

BattleMarket_EventScript_AfterStall_Text_0:
# 122 "data/scripts/battle_market.pory"
	.string "That's your six stalls! Take your\n"
	.string "basket to the Chef and start cooking.$"

BattleMarket_EventScript_AfterStall_Text_1:
# 124 "data/scripts/battle_market.pory"
	.string "Stalls left to battle this service:\n"
	.string "{STR_VAR_2}.$"

BattleMarket_EventScript_BasketFull_Text_0:
# 132 "data/scripts/battle_market.pory"
	.string "Your basket is full! Drop something to\n"
	.string "make room for the {STR_VAR_1}?$"

BattleMarket_EventScript_BasketFull_Text_1:
# 135 "data/scripts/battle_market.pory"
	.string "Keep my basket$"

BattleMarket_EventScript_PushBasket_Text_0:
# 145 "data/scripts/battle_market.pory"
	.string "{STR_VAR_1}$"

BattleMarket_EventScript_ChefMenu_Text_0:
# 175 "data/scripts/battle_market.pory"
	.string "Chef: What do you need?$"

BattleMarket_EventScript_ChefMenu_Text_1:
# 177 "data/scripts/battle_market.pory"
	.string "Order ticket$"

BattleMarket_EventScript_ChefMenu_Text_2:
# 178 "data/scripts/battle_market.pory"
	.string "Snack$"

BattleMarket_EventScript_ChefMenu_Text_3:
# 180 "data/scripts/battle_market.pory"
	.string "Cook!$"

BattleMarket_EventScript_ChefMenu_Text_4:
# 182 "data/scripts/battle_market.pory"
	.string "Quit the Market$"

BattleMarket_EventScript_ChefMenu_Text_5:
# 183 "data/scripts/battle_market.pory"
	.string "Nothing$"

BattleMarket_EventScript_ChefMenu_Text_6:
# 188 "data/scripts/battle_market.pory"
	.string "Chef: The order is {STR_VAR_1},\n"
	.string "{STR_VAR_2}, heat {STR_VAR_3}.$"

BattleMarket_EventScript_ChefMenu_Text_7:
# 195 "data/scripts/battle_market.pory"
	.string "Chef: Hang up your apron and leave the\n"
	.string "Market?$"

BattleMarket_EventScript_ChefMenu_Text_8:
# 201 "data/scripts/battle_market.pory"
	.string "Chef: Off you go, then!$"

BattleMarket_EventScript_Snack_Text_0:
# 207 "data/scripts/battle_market.pory"
	.string "Chef: Eat an ingredient for a boost in\n"
	.string "your next battle? It won't go in the\l"
	.string "curry, mind.$"

BattleMarket_EventScript_Snack_Text_1:
# 210 "data/scripts/battle_market.pory"
	.string "Cancel$"

BattleMarket_EventScript_Snack_Text_2:
# 217 "data/scripts/battle_market.pory"
	.string "{PLAYER}'s team shared the\n"
	.string "{STR_VAR_1}! Their {STR_VAR_2}\l"
	.string "will rise in the next battle.$"

BattleMarket_EventScript_Cook_Text_0:
# 222 "data/scripts/battle_market.pory"
	.string "Chef: Pick up to five ingredients for\n"
	.string "the pot.$"

BattleMarket_EventScript_CookMenu_Text_0:
# 231 "data/scripts/battle_market.pory"
	.string "Cook it!$"

BattleMarket_EventScript_CookMenu_Text_1:
# 232 "data/scripts/battle_market.pory"
	.string "Not yet$"

BattleMarket_EventScript_CookMenu_Text_2:
# 242 "data/scripts/battle_market.pory"
	.string "Chef: The pot's full! Five ingredients\n"
	.string "at most.$"

BattleMarket_EventScript_CookIt_Text_0:
# 249 "data/scripts/battle_market.pory"
	.string "Chef: Into the pot it goes. Ready?$"

BattleMarket_EventScript_CookIt_Text_1:
# 258 "data/scripts/battle_market.pory"
	.string "Chef: No base, or no main... That isn't\n"
	.string "the order at all!$"

BattleMarket_EventScript_CookIt_Text_2:
# 261 "data/scripts/battle_market.pory"
	.string "Chef: The dish scores {STR_VAR_2}.\n"
	.string "Grade {STR_VAR_1}!$"

BattleMarket_EventScript_Serve_Text_0:
# 273 "data/scripts/battle_market.pory"
	.string "The Head Chef takes a seat. Time to\n"
	.string "serve!$"

BattleMarket_EventScript_Serve_Text_1:
# 275 "data/scripts/battle_market.pory"
	.string "A Food Critic takes a seat. Time to\n"
	.string "serve!$"

BattleMarket_EventScript_Serve_Text_2:
# 277 "data/scripts/battle_market.pory"
	.string "Fill the diner's cravings to refresh\n"
	.string "your team. First up: {STR_VAR_2}.$"

BattleMarket_EventScript_Serve_Text_3:
# 283 "data/scripts/battle_market.pory"
	.string "Diner: Let's see if this curry is worth\n"
	.string "the wait!$"

BattleMarket_EventScript_Serve_Text_4:
# 299 "data/scripts/battle_market.pory"
	.string "{PLAYER}'s Pokétopia Pass got the\n"
	.string "{STR_VAR_1}!$"

BattleMarket_EventScript_SetOver_Text_0:
# 308 "data/scripts/battle_market.pory"
	.string "Chef: Service complete! Services\n"
	.string "cleared: {STR_VAR_1}. Ready for the\l"
	.string "next one?$"

BattleMarket_EventScript_SetOver_Text_1:
# 311 "data/scripts/battle_market.pory"
	.string "Chef: Your team's had a rest. Here\n"
	.string "comes the next order!$"

BattleMarket_EventScript_Lost_Text_0:
# 321 "data/scripts/battle_market.pory"
	.string "Your team is out of steam... The Market\n"
	.string "run is over. Services cleared:\l"
	.string "{STR_VAR_1}.$"
