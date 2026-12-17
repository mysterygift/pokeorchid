BattleResort_Syndicate_MapScripts::
# 4 "data/maps/BattleResort_Syndicate/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, BattleResort_Syndicate_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

BattleResort_Syndicate_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 5 "data/maps/BattleResort_Syndicate/scripts.pory"
	goto_if_set FLAG_SYNDICATE_MEMBER, BattleResort_Syndicate_MapScripts_MAP_SCRIPT_ON_TRANSITION_1
	return

BattleResort_Syndicate_MapScripts_MAP_SCRIPT_ON_TRANSITION_1:
# 6 "data/maps/BattleResort_Syndicate/scripts.pory"
	setobjectxyperm LOCALID_SYNDICATE_DOORKEEPER, 4, 5
# 7 "data/maps/BattleResort_Syndicate/scripts.pory"
	setobjectmovementtype LOCALID_SYNDICATE_DOORKEEPER, MOVEMENT_TYPE_FACE_RIGHT
	return


BattleResort_Syndicate_EventScript_ChooseMon::
# 14 "data/maps/BattleResort_Syndicate/scripts.pory"
	closemessage
# 15 "data/maps/BattleResort_Syndicate/scripts.pory"
	special ChoosePartyMon
# 16 "data/maps/BattleResort_Syndicate/scripts.pory"
	waitstate
# 17 "data/maps/BattleResort_Syndicate/scripts.pory"
	compare VAR_0x8004, PARTY_SIZE
	goto_if_ge BattleResort_Syndicate_EventScript_ChooseMon_2
# 21 "data/maps/BattleResort_Syndicate/scripts.pory"
	callnative Syndicate_LookAtMon
# 22 "data/maps/BattleResort_Syndicate/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq BattleResort_Syndicate_EventScript_ChooseMon_5
BattleResort_Syndicate_EventScript_ChooseMon_4:
	return

BattleResort_Syndicate_EventScript_ChooseMon_2:
# 18 "data/maps/BattleResort_Syndicate/scripts.pory"
	setvar VAR_RESULT, FALSE
	return

BattleResort_Syndicate_EventScript_ChooseMon_5:
# 23 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_ChooseMon_Text_0
# 24 "data/maps/BattleResort_Syndicate/scripts.pory"
	setvar VAR_RESULT, FALSE
	goto BattleResort_Syndicate_EventScript_ChooseMon_4


BattleResort_Syndicate_EventScript_Doorkeeper::
# 30 "data/maps/BattleResort_Syndicate/scripts.pory"
	lock
# 31 "data/maps/BattleResort_Syndicate/scripts.pory"
	faceplayer
# 32 "data/maps/BattleResort_Syndicate/scripts.pory"
	goto_if_set FLAG_SYNDICATE_MEMBER, BattleResort_Syndicate_EventScript_Doorkeeper_2
# 37 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Doorkeeper_Text_1, MSGBOX_YESNO
# 38 "data/maps/BattleResort_Syndicate/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BattleResort_Syndicate_EventScript_Doorkeeper_5
# 43 "data/maps/BattleResort_Syndicate/scripts.pory"
	call BattleResort_Syndicate_EventScript_ChooseMon
# 44 "data/maps/BattleResort_Syndicate/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq BattleResort_Syndicate_EventScript_Doorkeeper_8
# 48 "data/maps/BattleResort_Syndicate/scripts.pory"
	compare VAR_0x8006, SYNDICATE_RIBBONS_TO_JOIN
	goto_if_lt BattleResort_Syndicate_EventScript_Doorkeeper_11
# 53 "data/maps/BattleResort_Syndicate/scripts.pory"
	setflag FLAG_SYNDICATE_MEMBER
# 54 "data/maps/BattleResort_Syndicate/scripts.pory"
	playfanfare MUS_LEVEL_UP
# 55 "data/maps/BattleResort_Syndicate/scripts.pory"
	message BattleResort_Syndicate_EventScript_Doorkeeper_Text_4
# 56 "data/maps/BattleResort_Syndicate/scripts.pory"
	waitmessage
# 57 "data/maps/BattleResort_Syndicate/scripts.pory"
	waitfanfare
# 58 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Doorkeeper_Text_5
# 59 "data/maps/BattleResort_Syndicate/scripts.pory"
	closemessage
# 60 "data/maps/BattleResort_Syndicate/scripts.pory"
	applymovement LOCALID_SYNDICATE_DOORKEEPER, BattleResort_Syndicate_Movement_StepAside
# 61 "data/maps/BattleResort_Syndicate/scripts.pory"
	waitmovement 0
# 62 "data/maps/BattleResort_Syndicate/scripts.pory"
	setobjectxyperm LOCALID_SYNDICATE_DOORKEEPER, 4, 5
# 63 "data/maps/BattleResort_Syndicate/scripts.pory"
	release
	end

BattleResort_Syndicate_EventScript_Doorkeeper_2:
# 33 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Doorkeeper_Text_0
# 34 "data/maps/BattleResort_Syndicate/scripts.pory"
	release
	end

BattleResort_Syndicate_EventScript_Doorkeeper_5:
# 39 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Doorkeeper_Text_2
# 40 "data/maps/BattleResort_Syndicate/scripts.pory"
	release
	end

BattleResort_Syndicate_EventScript_Doorkeeper_8:
# 45 "data/maps/BattleResort_Syndicate/scripts.pory"
	release
	end

BattleResort_Syndicate_EventScript_Doorkeeper_11:
# 49 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Doorkeeper_Text_3
# 50 "data/maps/BattleResort_Syndicate/scripts.pory"
	release
	end


# 67 "data/maps/BattleResort_Syndicate/scripts.pory"
BattleResort_Syndicate_Movement_StepAside:
# 67 "data/maps/BattleResort_Syndicate/scripts.pory"
	walk_up
# 67 "data/maps/BattleResort_Syndicate/scripts.pory"
	walk_left
# 67 "data/maps/BattleResort_Syndicate/scripts.pory"
	face_right
	step_end

BattleResort_Syndicate_EventScript_Seller::
# 72 "data/maps/BattleResort_Syndicate/scripts.pory"
	lock
# 73 "data/maps/BattleResort_Syndicate/scripts.pory"
	faceplayer
# 74 "data/maps/BattleResort_Syndicate/scripts.pory"
	goto_if_unset FLAG_SYNDICATE_MEMBER, BattleResort_Syndicate_EventScript_Seller_2
# 79 "data/maps/BattleResort_Syndicate/scripts.pory"
	showmoneybox 0, 0
# 80 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Seller_Text_1
# 81 "data/maps/BattleResort_Syndicate/scripts.pory"
	dynmultichoice 0, 4, FALSE, 4, 0, DYN_MULTICHOICE_CB_NONE, BattleResort_Syndicate_EventScript_Seller_Text_2, BattleResort_Syndicate_EventScript_Seller_Text_3, BattleResort_Syndicate_EventScript_Seller_Text_4, BattleResort_Syndicate_EventScript_Seller_Text_5
# 82 "data/maps/BattleResort_Syndicate/scripts.pory"
	switch VAR_RESULT
# 83 "data/maps/BattleResort_Syndicate/scripts.pory"
	case 0, BattleResort_Syndicate_EventScript_Seller_6
# 84 "data/maps/BattleResort_Syndicate/scripts.pory"
	case 1, BattleResort_Syndicate_EventScript_Seller_7
# 85 "data/maps/BattleResort_Syndicate/scripts.pory"
	case 2, BattleResort_Syndicate_EventScript_Seller_8
# 86 "data/maps/BattleResort_Syndicate/scripts.pory"
	goto BattleResort_Syndicate_EventScript_SellerBye
BattleResort_Syndicate_EventScript_Seller_4:
# 88 "data/maps/BattleResort_Syndicate/scripts.pory"
	copyvar VAR_TEMP_2, VAR_0x8005
# 89 "data/maps/BattleResort_Syndicate/scripts.pory"
	call BattleResort_Syndicate_EventScript_CheckPrice
# 90 "data/maps/BattleResort_Syndicate/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq BattleResort_Syndicate_EventScript_Seller_11
BattleResort_Syndicate_EventScript_Seller_10:
# 94 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Seller_Text_7
# 95 "data/maps/BattleResort_Syndicate/scripts.pory"
	hidemoneybox
# 96 "data/maps/BattleResort_Syndicate/scripts.pory"
	call BattleResort_Syndicate_EventScript_ChooseMon
# 97 "data/maps/BattleResort_Syndicate/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq BattleResort_Syndicate_EventScript_Seller_14
BattleResort_Syndicate_EventScript_Seller_13:
# 100 "data/maps/BattleResort_Syndicate/scripts.pory"
	copyvar VAR_0x8005, VAR_TEMP_2
# 101 "data/maps/BattleResort_Syndicate/scripts.pory"
	callnative Syndicate_HasRibbon
# 102 "data/maps/BattleResort_Syndicate/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleResort_Syndicate_EventScript_Seller_17
BattleResort_Syndicate_EventScript_Seller_16:
# 106 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Seller_Text_9, MSGBOX_YESNO
# 107 "data/maps/BattleResort_Syndicate/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BattleResort_Syndicate_EventScript_Seller_20
BattleResort_Syndicate_EventScript_Seller_19:
# 110 "data/maps/BattleResort_Syndicate/scripts.pory"
	switch VAR_0x8005
# 111 "data/maps/BattleResort_Syndicate/scripts.pory"
	case SYNDICATE_RIBBON_GORGEOUS, BattleResort_Syndicate_EventScript_Seller_24
# 112 "data/maps/BattleResort_Syndicate/scripts.pory"
	case SYNDICATE_RIBBON_ROYAL, BattleResort_Syndicate_EventScript_Seller_25
# 113 "data/maps/BattleResort_Syndicate/scripts.pory"
	removemoney SYNDICATE_PRICE_GORGEOUS_ROYAL
BattleResort_Syndicate_EventScript_Seller_22:
# 115 "data/maps/BattleResort_Syndicate/scripts.pory"
	playse SE_SHOP
# 116 "data/maps/BattleResort_Syndicate/scripts.pory"
	waitse
# 117 "data/maps/BattleResort_Syndicate/scripts.pory"
	call BattleResort_Syndicate_EventScript_PinOn
# 118 "data/maps/BattleResort_Syndicate/scripts.pory"
	goto BattleResort_Syndicate_EventScript_SellerBye
	return

BattleResort_Syndicate_EventScript_Seller_2:
# 75 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Seller_Text_0
# 76 "data/maps/BattleResort_Syndicate/scripts.pory"
	release
	end

BattleResort_Syndicate_EventScript_Seller_6:
# 83 "data/maps/BattleResort_Syndicate/scripts.pory"
	setvar VAR_0x8005, SYNDICATE_RIBBON_GORGEOUS
	goto BattleResort_Syndicate_EventScript_Seller_4

BattleResort_Syndicate_EventScript_Seller_7:
# 84 "data/maps/BattleResort_Syndicate/scripts.pory"
	setvar VAR_0x8005, SYNDICATE_RIBBON_ROYAL
	goto BattleResort_Syndicate_EventScript_Seller_4

BattleResort_Syndicate_EventScript_Seller_8:
# 85 "data/maps/BattleResort_Syndicate/scripts.pory"
	setvar VAR_0x8005, SYNDICATE_RIBBON_GORGEOUS_ROYAL
	goto BattleResort_Syndicate_EventScript_Seller_4

BattleResort_Syndicate_EventScript_Seller_11:
# 91 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Seller_Text_6
# 92 "data/maps/BattleResort_Syndicate/scripts.pory"
	goto BattleResort_Syndicate_EventScript_SellerBye
	goto BattleResort_Syndicate_EventScript_Seller_10

BattleResort_Syndicate_EventScript_Seller_14:
# 98 "data/maps/BattleResort_Syndicate/scripts.pory"
	goto BattleResort_Syndicate_EventScript_SellerBye
	goto BattleResort_Syndicate_EventScript_Seller_13

BattleResort_Syndicate_EventScript_Seller_17:
# 103 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Seller_Text_8
# 104 "data/maps/BattleResort_Syndicate/scripts.pory"
	goto BattleResort_Syndicate_EventScript_SellerBye
	goto BattleResort_Syndicate_EventScript_Seller_16

BattleResort_Syndicate_EventScript_Seller_20:
# 108 "data/maps/BattleResort_Syndicate/scripts.pory"
	goto BattleResort_Syndicate_EventScript_SellerBye
	goto BattleResort_Syndicate_EventScript_Seller_19

BattleResort_Syndicate_EventScript_Seller_24:
# 111 "data/maps/BattleResort_Syndicate/scripts.pory"
	removemoney SYNDICATE_PRICE_GORGEOUS
	goto BattleResort_Syndicate_EventScript_Seller_22

BattleResort_Syndicate_EventScript_Seller_25:
# 112 "data/maps/BattleResort_Syndicate/scripts.pory"
	removemoney SYNDICATE_PRICE_ROYAL
	goto BattleResort_Syndicate_EventScript_Seller_22


BattleResort_Syndicate_EventScript_CheckPrice::
# 122 "data/maps/BattleResort_Syndicate/scripts.pory"
	switch VAR_0x8005
# 123 "data/maps/BattleResort_Syndicate/scripts.pory"
	case SYNDICATE_RIBBON_GORGEOUS, BattleResort_Syndicate_EventScript_CheckPrice_3
# 124 "data/maps/BattleResort_Syndicate/scripts.pory"
	case SYNDICATE_RIBBON_ROYAL, BattleResort_Syndicate_EventScript_CheckPrice_4
# 125 "data/maps/BattleResort_Syndicate/scripts.pory"
	checkmoney SYNDICATE_PRICE_GORGEOUS_ROYAL
BattleResort_Syndicate_EventScript_CheckPrice_1:
	return

BattleResort_Syndicate_EventScript_CheckPrice_3:
# 123 "data/maps/BattleResort_Syndicate/scripts.pory"
	checkmoney SYNDICATE_PRICE_GORGEOUS
	goto BattleResort_Syndicate_EventScript_CheckPrice_1

BattleResort_Syndicate_EventScript_CheckPrice_4:
# 124 "data/maps/BattleResort_Syndicate/scripts.pory"
	checkmoney SYNDICATE_PRICE_ROYAL
	goto BattleResort_Syndicate_EventScript_CheckPrice_1


BattleResort_Syndicate_EventScript_SellerBye::
# 131 "data/maps/BattleResort_Syndicate/scripts.pory"
	hidemoneybox
# 132 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_SellerBye_Text_0
# 133 "data/maps/BattleResort_Syndicate/scripts.pory"
	release
	end


BattleResort_Syndicate_EventScript_PinOn::
# 139 "data/maps/BattleResort_Syndicate/scripts.pory"
	callnative Syndicate_HasRibbon
# 140 "data/maps/BattleResort_Syndicate/scripts.pory"
	callnative Syndicate_GiveRibbon
# 141 "data/maps/BattleResort_Syndicate/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 142 "data/maps/BattleResort_Syndicate/scripts.pory"
	message BattleResort_Syndicate_EventScript_PinOn_Text_0
# 143 "data/maps/BattleResort_Syndicate/scripts.pory"
	waitmessage
# 144 "data/maps/BattleResort_Syndicate/scripts.pory"
	waitfanfare
	return


BattleResort_Syndicate_EventScript_Trainer::
# 151 "data/maps/BattleResort_Syndicate/scripts.pory"
	lock
# 152 "data/maps/BattleResort_Syndicate/scripts.pory"
	faceplayer
# 153 "data/maps/BattleResort_Syndicate/scripts.pory"
	specialvar VAR_RESULT, LeadMonHasEffortRibbon
# 154 "data/maps/BattleResort_Syndicate/scripts.pory"
	compare VAR_RESULT, TRUE
	goto_if_eq BattleResort_Syndicate_EventScript_Trainer_2
# 159 "data/maps/BattleResort_Syndicate/scripts.pory"
	specialvar VAR_RESULT, Special_AreLeadMonEVsMaxedOut
# 160 "data/maps/BattleResort_Syndicate/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq BattleResort_Syndicate_EventScript_Trainer_5
# 165 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Trainer_Text_2
# 166 "data/maps/BattleResort_Syndicate/scripts.pory"
	special GiveLeadMonEffortRibbon
# 167 "data/maps/BattleResort_Syndicate/scripts.pory"
	playfanfare MUS_OBTAIN_ITEM
# 168 "data/maps/BattleResort_Syndicate/scripts.pory"
	message BattleResort_Syndicate_EventScript_Trainer_Text_3
# 169 "data/maps/BattleResort_Syndicate/scripts.pory"
	waitmessage
# 170 "data/maps/BattleResort_Syndicate/scripts.pory"
	waitfanfare
# 171 "data/maps/BattleResort_Syndicate/scripts.pory"
	release
	end

BattleResort_Syndicate_EventScript_Trainer_2:
# 155 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Trainer_Text_0
# 156 "data/maps/BattleResort_Syndicate/scripts.pory"
	release
	end

BattleResort_Syndicate_EventScript_Trainer_5:
# 161 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Trainer_Text_1
# 162 "data/maps/BattleResort_Syndicate/scripts.pory"
	release
	end


BattleResort_Syndicate_EventScript_Registrar::
# 178 "data/maps/BattleResort_Syndicate/scripts.pory"
	lock
# 179 "data/maps/BattleResort_Syndicate/scripts.pory"
	faceplayer
# 180 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Registrar_Text_0, MSGBOX_YESNO
# 181 "data/maps/BattleResort_Syndicate/scripts.pory"
	compare VAR_RESULT, NO
	goto_if_eq BattleResort_Syndicate_EventScript_Registrar_2
# 186 "data/maps/BattleResort_Syndicate/scripts.pory"
	call BattleResort_Syndicate_EventScript_ChooseMon
# 187 "data/maps/BattleResort_Syndicate/scripts.pory"
	compare VAR_RESULT, FALSE
	goto_if_eq BattleResort_Syndicate_EventScript_Registrar_5
# 191 "data/maps/BattleResort_Syndicate/scripts.pory"
	compare VAR_0x8006, 0
	goto_if_eq BattleResort_Syndicate_EventScript_Registrar_8
# 196 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Registrar_Text_3
# 197 "data/maps/BattleResort_Syndicate/scripts.pory"
	callnative Syndicate_ReadRibbons
# 198 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox gStringVar4
# 199 "data/maps/BattleResort_Syndicate/scripts.pory"
	release
	end

BattleResort_Syndicate_EventScript_Registrar_2:
# 182 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Registrar_Text_1
# 183 "data/maps/BattleResort_Syndicate/scripts.pory"
	release
	end

BattleResort_Syndicate_EventScript_Registrar_5:
# 188 "data/maps/BattleResort_Syndicate/scripts.pory"
	release
	end

BattleResort_Syndicate_EventScript_Registrar_8:
# 192 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Registrar_Text_2
# 193 "data/maps/BattleResort_Syndicate/scripts.pory"
	release
	end


BattleResort_Syndicate_EventScript_Board::
# 204 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Board_Text_0, MSGBOX_SIGN
	return


BattleResort_Syndicate_EventScript_RichBoy::
# 208 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_RichBoy_Text_0, MSGBOX_NPC
	return


BattleResort_Syndicate_EventScript_Milotic::
# 212 "data/maps/BattleResort_Syndicate/scripts.pory"
	lock
# 213 "data/maps/BattleResort_Syndicate/scripts.pory"
	faceplayer
# 214 "data/maps/BattleResort_Syndicate/scripts.pory"
	waitse
# 215 "data/maps/BattleResort_Syndicate/scripts.pory"
	playmoncry SPECIES_MILOTIC, CRY_MODE_NORMAL
# 216 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Milotic_Text_0
# 217 "data/maps/BattleResort_Syndicate/scripts.pory"
	waitmoncry
# 218 "data/maps/BattleResort_Syndicate/scripts.pory"
	release
	end


BattleResort_Syndicate_EventScript_Collector::
# 223 "data/maps/BattleResort_Syndicate/scripts.pory"
	msgbox BattleResort_Syndicate_EventScript_Collector_Text_0, MSGBOX_NPC
	return


BattleResort_Syndicate_EventScript_ChooseMon_Text_0:
# 23 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "An Egg? How charming. Do come back when\n"
	.string "it's somebody.$"

BattleResort_Syndicate_EventScript_Doorkeeper_Text_0:
# 33 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Good day to you. The water garden is\n"
	.string "straight through.$"

BattleResort_Syndicate_EventScript_Doorkeeper_Text_1:
# 37 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Welcome to the Ribbon Syndicate, where\n"
	.string "every Pokémon is somebody.\p"
	.string "The garden's for members. To join, show\n"
	.string "me a Pokémon with a ribbon. Have you got\l"
	.string "one?$"

BattleResort_Syndicate_EventScript_Doorkeeper_Text_2:
# 39 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Another time, then. The carpet's free to\n"
	.string "stand on.$"

BattleResort_Syndicate_EventScript_Doorkeeper_Text_3:
# 49 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "{STR_VAR_1} hasn't a ribbon on it.\n"
	.string "Not one!\p"
	.string "The Champion's friends wear a fine one,\n"
	.string "and the lady in the corner rewards a\l"
	.string "hard worker.$"

BattleResort_Syndicate_EventScript_Doorkeeper_Text_4:
# 55 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Oh, splendid! Congratulations,\n"
	.string "{STR_VAR_1}. And you're welcome too,\l"
	.string "{PLAYER}.$"

BattleResort_Syndicate_EventScript_Doorkeeper_Text_5:
# 58 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Do go through. The water garden's\n"
	.string "lovely at any hour.$"

BattleResort_Syndicate_EventScript_Seller_Text_0:
# 75 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Our ribbons are for members, dear. The\n"
	.string "gentleman by the other door will see to\l"
	.string "you.$"

BattleResort_Syndicate_EventScript_Seller_Text_1:
# 80 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Some ribbons are earned. Ours are\n"
	.string "bought, which is much quicker. What\l"
	.string "would you like?$"

BattleResort_Syndicate_EventScript_Seller_Text_2:
# 81 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Gorgeous  ¥10,000$"

BattleResort_Syndicate_EventScript_Seller_Text_3:
# 81 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Royal  ¥100,000$"

BattleResort_Syndicate_EventScript_Seller_Text_4:
# 81 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Gorgeous Royal  ¥999,999$"

BattleResort_Syndicate_EventScript_Seller_Text_5:
# 81 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Nothing today$"

BattleResort_Syndicate_EventScript_Seller_Text_6:
# 91 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Ah. I'm afraid that one's a little beyond\n"
	.string "you today.$"

BattleResort_Syndicate_EventScript_Seller_Text_7:
# 94 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Excellent taste! And who's the lucky\n"
	.string "one?$"

BattleResort_Syndicate_EventScript_Seller_Text_8:
# 103 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "{STR_VAR_1} is wearing its\n"
	.string "{STR_VAR_2} already, dear.$"

BattleResort_Syndicate_EventScript_Seller_Text_9:
# 106 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "The {STR_VAR_2}, for\n"
	.string "{STR_VAR_1}? There are no refunds.$"

BattleResort_Syndicate_EventScript_SellerBye_Text_0:
# 132 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Do stay beautiful.$"

BattleResort_Syndicate_EventScript_PinOn_Text_0:
# 142 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "{STR_VAR_1} was given the\n"
	.string "{STR_VAR_2}!$"

BattleResort_Syndicate_EventScript_Trainer_Text_0:
# 155 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Look at that Effort Ribbon! Earned, not\n"
	.string "bought. I like your one in front best of\l"
	.string "all of them.$"

BattleResort_Syndicate_EventScript_Trainer_Text_1:
# 161 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Anyone can buy a ribbon. I give mine to\n"
	.string "Pokémon who can't possibly train any\l"
	.string "harder. Put yours at the front of your\l"
	.string "team when it's there.$"

BattleResort_Syndicate_EventScript_Trainer_Text_2:
# 165 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Oh, your one in front has worked itself\n"
	.string "to the bone! That deserves a ribbon.$"

BattleResort_Syndicate_EventScript_Trainer_Text_3:
# 168 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Your first Pokémon was given the\n"
	.string "Effort Ribbon!$"

BattleResort_Syndicate_EventScript_Registrar_Text_0:
# 180 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "I keep the register. Show me a Pokémon,\n"
	.string "and I'll tell you every ribbon it's ever\l"
	.string "had. Shall we?$"

BattleResort_Syndicate_EventScript_Registrar_Text_1:
# 182 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "I'll be here. The register doesn't keep\n"
	.string "itself.$"

BattleResort_Syndicate_EventScript_Registrar_Text_2:
# 192 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "{STR_VAR_1}… {STR_VAR_1}… No.\n"
	.string "There's a whole clean page waiting.$"

BattleResort_Syndicate_EventScript_Registrar_Text_3:
# 196 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "{STR_VAR_1}! Ribbons in the\n"
	.string "register: {STR_VAR_3}$"

BattleResort_Syndicate_EventScript_Board_Text_0:
# 204 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Ribbon Syndicate notices\p"
	.string "“Will whoever combed the Persian please\n"
	.string "own up.”\p"
	.string "“The Syndicate Ribbon is for Pokémon\n"
	.string "with ten ribbons. See Madam Goh in the\l"
	.string "garden.”$"

BattleResort_Syndicate_EventScript_RichBoy_Text_0:
# 208 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Milotic won't come down from here. She's\n"
	.string "decided she lives in a palace now.$"

BattleResort_Syndicate_EventScript_Milotic_Text_0:
# 216 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "Milotic is looking at you as if you were\n"
	.string "the help.$"

BattleResort_Syndicate_EventScript_Collector_Text_0:
# 223 "data/maps/BattleResort_Syndicate/scripts.pory"
	.string "A ribbon for being Champion, a ribbon\n"
	.string "for hard work, and a ribbon for being\l"
	.string "loved. I know them all. I only need a\l"
	.string "Pokémon.$"
