PinestampTown_House3_MapScripts::
	.byte 0


PinestampTown_House3_EventScript_Npc1::
# 4 "data/maps/PinestampTown_House3/scripts.pory"
	lock
# 5 "data/maps/PinestampTown_House3/scripts.pory"
	faceplayer
# 6 "data/maps/PinestampTown_House3/scripts.pory"
	callnative Allotment_GetState
# 7 "data/maps/PinestampTown_House3/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_STATE_STARTED
	goto_if_ne PinestampTown_House3_EventScript_Npc1_2
# 12 "data/maps/PinestampTown_House3/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_RESIDENT_CARVER
# 13 "data/maps/PinestampTown_House3/scripts.pory"
	callnative Allotment_Chat
# 14 "data/maps/PinestampTown_House3/scripts.pory"
	copyvar VAR_0x8009, VAR_RESULT
# 15 "data/maps/PinestampTown_House3/scripts.pory"
	call PinestampAllotments_EventScript_PerkNews
# 16 "data/maps/PinestampTown_House3/scripts.pory"
	call PinestampAllotments_EventScript_TycoonTalk
# 17 "data/maps/PinestampTown_House3/scripts.pory"
	switch VAR_0x8009
# 18 "data/maps/PinestampTown_House3/scripts.pory"
	case 0, PinestampTown_House3_EventScript_Npc1_6
# 19 "data/maps/PinestampTown_House3/scripts.pory"
	case 1, PinestampTown_House3_EventScript_Npc1_7
# 20 "data/maps/PinestampTown_House3/scripts.pory"
	message PinestampTown_House3_EventScript_Npc1_Text_2
PinestampTown_House3_EventScript_Npc1_4:
# 22 "data/maps/PinestampTown_House3/scripts.pory"
	call PinestampAllotments_EventScript_Neighbour
# 23 "data/maps/PinestampTown_House3/scripts.pory"
	compare VAR_RESULT, ALLOTMENT_TALK_FURNITURE
	goto_if_eq PinestampTown_House3_EventScript_Npc1_10
PinestampTown_House3_EventScript_Npc1_9:
# 29 "data/maps/PinestampTown_House3/scripts.pory"
	msgbox PinestampTown_House3_EventScript_Npc1_Text_4
# 30 "data/maps/PinestampTown_House3/scripts.pory"
	release
	end

PinestampTown_House3_EventScript_Npc1_2:
# 8 "data/maps/PinestampTown_House3/scripts.pory"
	msgbox PinestampTown_House3_EventScript_Npc1_Text_0
# 9 "data/maps/PinestampTown_House3/scripts.pory"
	release
	end

PinestampTown_House3_EventScript_Npc1_6:
# 18 "data/maps/PinestampTown_House3/scripts.pory"
	message PinestampTown_House3_EventScript_Npc1_Text_0
	goto PinestampTown_House3_EventScript_Npc1_4

PinestampTown_House3_EventScript_Npc1_7:
# 19 "data/maps/PinestampTown_House3/scripts.pory"
	message PinestampTown_House3_EventScript_Npc1_Text_1
	goto PinestampTown_House3_EventScript_Npc1_4

PinestampTown_House3_EventScript_Npc1_10:
# 24 "data/maps/PinestampTown_House3/scripts.pory"
	setvar VAR_0x8004, ALLOTMENT_SHOP_CARVER
# 25 "data/maps/PinestampTown_House3/scripts.pory"
	showmoneybox 0, 0
# 26 "data/maps/PinestampTown_House3/scripts.pory"
	message PinestampTown_House3_EventScript_Npc1_Text_3
# 27 "data/maps/PinestampTown_House3/scripts.pory"
	call PinestampAllotments_EventScript_FurnitureShop
	goto PinestampTown_House3_EventScript_Npc1_9


PinestampTown_House3_EventScript_Npc1_Text_0:
# 8 "data/maps/PinestampTown_House3/scripts.pory"
	.string "I carve little Pokémon out of pine wood.\n"
	.string "The Zigzagoon ones sell best.$"

PinestampTown_House3_EventScript_Npc1_Text_1:
# 19 "data/maps/PinestampTown_House3/scripts.pory"
	.string "The trick is to look at the wood until\n"
	.string "you can see the Pokémon. Then you take\l"
	.string "away everything else.$"

PinestampTown_House3_EventScript_Npc1_Text_2:
# 20 "data/maps/PinestampTown_House3/scripts.pory"
	.string "I tried carving sweetcorn once. Then I\n"
	.string "got hungry and had the real thing\l"
	.string "instead.$"

PinestampTown_House3_EventScript_Npc1_Text_3:
# 26 "data/maps/PinestampTown_House3/scripts.pory"
	.string "It's all pine, and I made every bit of it.\n"
	.string "What does the cottage need?$"

PinestampTown_House3_EventScript_Npc1_Text_4:
# 29 "data/maps/PinestampTown_House3/scripts.pory"
	.string "Watch out for splinters!$"
