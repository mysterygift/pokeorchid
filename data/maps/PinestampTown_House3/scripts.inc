PinestampTown_House3_MapScripts::
# 2 "data/maps/PinestampTown_House3/scripts.pory"
	map_script MAP_SCRIPT_ON_TRANSITION, PinestampTown_House3_MapScripts_MAP_SCRIPT_ON_TRANSITION
	.byte 0

PinestampTown_House3_MapScripts_MAP_SCRIPT_ON_TRANSITION:
# 3 "data/maps/PinestampTown_House3/scripts.pory"
	call PinestampTown_EventScript_CheckMarket
	return


PinestampTown_House3_EventScript_Npc1::
# 8 "data/maps/PinestampTown_House3/scripts.pory"
	lock
# 9 "data/maps/PinestampTown_House3/scripts.pory"
	faceplayer
# 10 "data/maps/PinestampTown_House3/scripts.pory"
	callnative Allotment_GetState
# 11 "data/maps/PinestampTown_House3/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_House3_EventScript_Npc1_2
# 16 "data/maps/PinestampTown_House3/scripts.pory"
	goto_if_set FLAG_TEMP_PINESTAMP_FESTIVAL, PinestampTown_House3_EventScript_Npc1_5
PinestampTown_House3_EventScript_Npc1_4:
# 19 "data/maps/PinestampTown_House3/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_CARVER
# 20 "data/maps/PinestampTown_House3/scripts.pory"
	callnative Allotment_Chat
# 21 "data/maps/PinestampTown_House3/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 22 "data/maps/PinestampTown_House3/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 23 "data/maps/PinestampTown_House3/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 24 "data/maps/PinestampTown_House3/scripts.pory"
	switch VAR_0x8009
# 25 "data/maps/PinestampTown_House3/scripts.pory"
	case 0, PinestampTown_House3_EventScript_Npc1_9
# 26 "data/maps/PinestampTown_House3/scripts.pory"
	case 1, PinestampTown_House3_EventScript_Npc1_10
# 27 "data/maps/PinestampTown_House3/scripts.pory"
	message PinestampTown_House3_EventScript_Npc1_Text_3
PinestampTown_House3_EventScript_Npc1_7:
# 29 "data/maps/PinestampTown_House3/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 30 "data/maps/PinestampTown_House3/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_FURNITURE
	goto_if_eq PinestampTown_House3_EventScript_Npc1_13
PinestampTown_House3_EventScript_Npc1_12:
# 36 "data/maps/PinestampTown_House3/scripts.pory"
	msgbox PinestampTown_House3_EventScript_Npc1_Text_5
# 37 "data/maps/PinestampTown_House3/scripts.pory"
	release
	end

PinestampTown_House3_EventScript_Npc1_2:
# 12 "data/maps/PinestampTown_House3/scripts.pory"
	msgbox PinestampTown_House3_EventScript_Npc1_Text_0
# 13 "data/maps/PinestampTown_House3/scripts.pory"
	release
	end

PinestampTown_House3_EventScript_Npc1_5:
# 17 "data/maps/PinestampTown_House3/scripts.pory"
	msgbox PinestampTown_House3_EventScript_Npc1_Text_1
	goto PinestampTown_House3_EventScript_Npc1_4

PinestampTown_House3_EventScript_Npc1_9:
# 25 "data/maps/PinestampTown_House3/scripts.pory"
	message PinestampTown_House3_EventScript_Npc1_Text_0
	goto PinestampTown_House3_EventScript_Npc1_7

PinestampTown_House3_EventScript_Npc1_10:
# 26 "data/maps/PinestampTown_House3/scripts.pory"
	message PinestampTown_House3_EventScript_Npc1_Text_2
	goto PinestampTown_House3_EventScript_Npc1_7

PinestampTown_House3_EventScript_Npc1_13:
# 31 "data/maps/PinestampTown_House3/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_SHOP_CARVER
# 32 "data/maps/PinestampTown_House3/scripts.pory"
	showmoneybox 0, 0
# 33 "data/maps/PinestampTown_House3/scripts.pory"
	message PinestampTown_House3_EventScript_Npc1_Text_4
# 34 "data/maps/PinestampTown_House3/scripts.pory"
	call PinestampAllotments_EventScript_FurnitureShop
	goto PinestampTown_House3_EventScript_Npc1_12


PinestampTown_House3_EventScript_Npc1_Text_0:
# 12 "data/maps/PinestampTown_House3/scripts.pory"
	.string "I carve little Pokémon out of pine wood.\n"
	.string "The Zigzagoon ones sell best.$"

PinestampTown_House3_EventScript_Npc1_Text_1:
# 17 "data/maps/PinestampTown_House3/scripts.pory"
	.string "See the gate? I carved that, twenty\n"
	.string "years ago. It sat in my shed until you\l"
	.string "came along. I always said we'd need it\l"
	.string "again.$"

PinestampTown_House3_EventScript_Npc1_Text_2:
# 26 "data/maps/PinestampTown_House3/scripts.pory"
	.string "The trick is to look at the wood until\n"
	.string "you can see the Pokémon. Then you take\l"
	.string "away everything else.$"

PinestampTown_House3_EventScript_Npc1_Text_3:
# 27 "data/maps/PinestampTown_House3/scripts.pory"
	.string "I tried carving sweetcorn once. Then I\n"
	.string "got hungry and had the real thing\l"
	.string "instead.$"

PinestampTown_House3_EventScript_Npc1_Text_4:
# 33 "data/maps/PinestampTown_House3/scripts.pory"
	.string "It's all pine, and I made every bit of it.\n"
	.string "What does the cottage need?$"

PinestampTown_House3_EventScript_Npc1_Text_5:
# 36 "data/maps/PinestampTown_House3/scripts.pory"
	.string "Watch out for splinters!$"
